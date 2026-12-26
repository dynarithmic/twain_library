using System;
using System.Text;
// One of the additional dtwain*.cs file needs to be added to your project for these definitions.
using Dynarithmic;
#if !DTWAIN_DYNAMIC
using Api = Dynarithmic.TwainAPI;
#endif 
using DTWAIN_ARRAY = System.IntPtr;

namespace Test
{    
    class Program
    {
        static void Main(string[] args)
        {
#if DTWAIN_DYNAMIC
            // Select the DLL that matches the process architecture.
            using (var api = new TwainAPI(IntPtr.Size == 8 ? "dtwain64u.dll" : "dtwain32u.dll"))
            {
                RunDemo(api);
            }
#else
            RunDemo();
#endif
        }

#if DTWAIN_DYNAMIC
        static void RunDemo(TwainAPI Api)
#else
        static void RunDemo()
#endif
        {
            // Initialize DTWAIN
            var TwainHandle = Api.DTWAIN_SysInitialize();
            if (TwainHandle == IntPtr.Zero)
                Console.WriteLine("TWAIN Failed to be initialized.  Exiting...");
            else
            {
                TwainAPI.DTwainCallback notificationCallback = (wParam, lParam, userData) =>
                {
                    var buffer = new StringBuilder(256);
                    Api.DTWAIN_GetTwainNameFromConstant(
                        TwainAPI.DTWAIN_CONSTANT_DTWAIN_TN, (int)wParam, buffer, buffer.Capacity);
                    string name = buffer.Length == 0 ? "DTWAIN internal notification" : buffer.ToString();
                    Console.WriteLine("{0} ({1})", name, wParam);
                    return 1;
                };

                try
                {
                    Api.DTWAIN_SetCallback(notificationCallback, 0);
                    Api.DTWAIN_EnableMsgNotify(1);

                    // Select a TWAIN Source from the TWAIN Dialog
                    var SelectedSource = Api.DTWAIN_SelectSource2(
                        IntPtr.Zero,
                        null,
                        0,
                        0,
                        TwainAPI.DTWAIN_DLG_CENTER_CURRENT_MONITOR |
                        TwainAPI.DTWAIN_DLG_SORTNAMES |
                        TwainAPI.DTWAIN_DLG_HIGHLIGHTFIRST);
                    if (SelectedSource != IntPtr.Zero)
                    {
                        // Display the product name of the Source
                        StringBuilder szInfo = new StringBuilder(256);
                        Api.DTWAIN_GetSourceProductName(SelectedSource, szInfo, 256);
                        Console.WriteLine("The source product name is " + szInfo.ToString());

                        // Get the capabilities the device supports
                        DTWAIN_ARRAY dtwain_array = IntPtr.Zero;
                        Api.DTWAIN_EnumSupportedCaps(SelectedSource, ref dtwain_array);

                        // Get the number of items in the array
                        int arrcount = Api.DTWAIN_ArrayGetCount(dtwain_array);
                        Console.WriteLine("There are " + arrcount + " device capabilities");

                        // Print each capability
                        for (int curCap = 1; curCap <= arrcount; ++curCap)
                        {
                            int int_val = 0;
                        
                            // Note that LONG values in the DTWAIN API are 32-bit integers.
                            Api.DTWAIN_ArrayGetAtLong(dtwain_array, curCap-1, ref int_val);
                            Api.DTWAIN_GetNameFromCap(int_val, szInfo, 256);
                            Console.WriteLine("Capability " + curCap + ": " + szInfo.ToString() + "  Value: " +                     int_val);
                        }

                        int status = 0;
                        // Acquire the BMP file named Test.bmp
                        Api.DTWAIN_AcquireFile(SelectedSource,
                                                    "Test.bmp",
                                                     TwainAPI.DTWAIN_BMP,
                                                     TwainAPI.DTWAIN_USENATIVE | TwainAPI.DTWAIN_USENAME,
                                                     TwainAPI.DTWAIN_PT_DEFAULT,
                                                     1,
                                                     1,
                                                     1,
                                                     ref status);
                    }
                }
                finally
                {
                    Api.DTWAIN_EnableMsgNotify(0);
                    Api.DTWAIN_SetCallback(null, 0);
                    Api.DTWAIN_SysDestroy();
                    GC.KeepAlive(notificationCallback);
                }
            }
        }
    }
}
