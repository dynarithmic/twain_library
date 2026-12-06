There are two basic methods of using the DTWAIN library within a Visual Basic application.  Basically, the two methods are as follows:

[Method 1:](#use_method_1) -- Have the program automatically load the appropriate DTWAIN DLL (dtwain32u.dll, dtwain32.dll, dtwain64u.dll, dtwain64.dll, etc.) depending on the language binding source file you have added to your project.  

[Method 2:](#use_method_2) -- At runtime, your application controls which one of the DTWAIN DLL's listed above is loaded (dynamically load DTWAIN at runtime).

----

<a name="use_method_1">

###### Using Method 1:

Use Method 1 if you are certain which DTWAIN DLL you want to be used for your application, and you are relying on the Windows operating to find the DLL's at runtime without your application having to specify the exact location of where the DLL will be found.  

Note that the DTWAIN DLL must be located where the [Windows DLL search logic](https://learn.microsoft.com/en-us/windows/win32/dlls/dynamic-link-library-search-order) will be used to find DLL's (which in simpler terms means that the DTWAIN DLL can be placed in the current executable directory, or a directory specified by the system PATH environment variable).  

In this case, you would add to your Visual Basic project one of the files below, depending on the DTWAIN DLL and whether to use the Unicode version of the library:

| Visual Basic interface file name       | Application type and DTWAIN DLL runtime       |
|----------------|----------------|
| dtwain32.vb | 32-bit ANSI using dtwain32.dll |
| dtwain32d.vb | 32-bit Debug ANSI using dtwain32d.dll |
| dtwain32u.vb | 32-bit Unicode using dtwain32u.dll |
| dtwain32ud.vb | 32-bit Debug Unicode using dtwain32ud.dll |
| dtwain64.vb | 64-bit ANSI using dtwain64.dll |
| dtwain64d.vb | 64-bit Debug ANSI using dtwain64d.dll |
| dtwain64u.vb | 64-bit Unicode using dtwain64u.dll |
| dtwain64ud.vb | 64-bit Debug Unicode using dtwain64ud.dll |

**Additional note: It is recommended to use the Unicode version of DTWAIN (dtwain32u.cs, dtwain32ud.cs, dtwain64u.cs or dtwain64ud.cs) for Visual Basic .NET applications.   Although the ANSI version of DTWAIN is usable within a Visual Basic .NET application, using the Unicode version ensures that the .NET marshalling of strings between the application and DTWAIN is done properly.**

----

<a name="use_method_2">

###### Using Method 2:

Use Method 2 if: 

   a) Your application is Unicode only,  

   and
   
   b) You want to load the DTWAIN DLL at runtime, where your application can control exactly which DTWAIN DLL is being loaded, as well as where to find the DTWAIN DLL (in other words, your application is not relying solely on the Windows DLL search logic to find the DLL)

In this case, you would add to your Visual Basic project the interface file **dtwain_dynamic.vb** to your project.

----
----
Here is a bare-bones Visual Basic example of selecting a TWAIN device, displaying the capabilities available on the device, and acquiring a BMP image from the TWAIN device.  The only additional requirement is to add one of the dtwain*.vb files mentioned above to your project.

In addition, if using the `dtwain_dynamic.vb` interface file, the `DTWAIN_DYNAMIC` compile constant should be defined for the project.

```vbnet
Option Explicit On
Option Strict On
#If Not DTWAIN_DYNAMIC Then
#Disable Warning BC42025
#End If

Imports System
Imports System.Text
Imports DTWAIN_ARRAY = System.IntPtr
#If DTWAIN_DYNAMIC Then
Imports Dynarithmic
#End If

' Include exactly one DTWAIN binding file. Unicode is recommended.
' Define DTWAIN_DYNAMIC=True for dtwain_dynamic.vb only.
Module Module1

    Sub Main()
#If DTWAIN_DYNAMIC Then
        Using api As New DTWAINAPI(If(IntPtr.Size = 8, "dtwain64u.dll", "dtwain32u.dll"))
            RunDemo(api)
        End Using
#Else
        RunDemo()
#End If
    End Sub

#If DTWAIN_DYNAMIC Then
    Private Sub RunDemo(api As DTWAINAPI)
#Else
    Private Sub RunDemo()
        Dim api As DTWAINAPI = Nothing
#End If
        Dim TwainHandle = api.DTWAIN_SysInitialize()
        If TwainHandle = IntPtr.Zero Then
            Console.WriteLine("TWAIN Failed to be initialized.  Exiting...")
            Return
        End If

        ' Define notification that simply captures all notifications and prints
        ' the notification name and value
        Dim notificationCallback As DTWAINAPI.DTwainCallback =
            Function(wParam As IntPtr, lParam As IntPtr, userData As IntPtr) As IntPtr
                Dim buffer As New StringBuilder(256)
                api.DTWAIN_GetTwainNameFromConstant(
                    DTWAINAPI.DTWAIN_CONSTANT_DTWAIN_TN,
                    wParam.ToInt32(), buffer, buffer.Capacity)
                Dim name As String = If(buffer.Length = 0,
                                        "DTWAIN internal notification", buffer.ToString())
                Console.WriteLine("{0} ({1})", name, wParam)
                Return New IntPtr(1)
            End Function

        Try
            ' Set up the callback for DTWAIN notifications
            api.DTWAIN_SetCallback(notificationCallback, 0)
            api.DTWAIN_EnableMsgNotify(1)

            ' Select a TWAIN Source
            Dim SelectedSource = api.DTWAIN_SelectSource2(
                IntPtr.Zero, "Select Source", 0, 0,
                DTWAINAPI.DTWAIN_DLG_CENTER_CURRENT_MONITOR Or
                DTWAINAPI.DTWAIN_DLG_SORTNAMES Or
                DTWAINAPI.DTWAIN_DLG_HIGHLIGHTFIRST)
            If SelectedSource <> IntPtr.Zero Then
                ' Display the product name of the Source
                Dim szInfo As New StringBuilder(256)
                api.DTWAIN_GetSourceProductName(SelectedSource, szInfo, 256)
                Console.WriteLine("The source product name is " + szInfo.ToString())

                ' Get the capabilities the device supports
                Dim dtwain_array As DTWAIN_ARRAY = IntPtr.Zero
                api.DTWAIN_EnumSupportedCaps(SelectedSource, dtwain_array)

                ' Get the number of items in the array
                Dim arrcount As Integer = api.DTWAIN_ArrayGetCount(dtwain_array)
                Console.WriteLine("There are " & arrcount & " device capabilities")

                ' Print each capability
                For curCap As Integer = 1 To arrcount
                    Dim int_val As Integer
                    ' Note that LONG values in the DTWAIN API are 32-bit integers.
                    api.DTWAIN_ArrayGetAtLong(dtwain_array, curCap - 1, int_val)
                    api.DTWAIN_GetNameFromCap(int_val, szInfo, 256)
                    Console.WriteLine("Capability " & curCap & ": " & szInfo.ToString() & "  Value: " & int_val)
                Next

                api.DTWAIN_ArrayDestroy(dtwain_array)

                Dim status As Integer = 0
                ' Acquire the BMP file named Test.bmp
                api.DTWAIN_AcquireFile(SelectedSource,
                                             "Test.bmp",
                                              DTWAINAPI.DTWAIN_BMP,
                                              DTWAINAPI.DTWAIN_USENATIVE Or DTWAINAPI.DTWAIN_USENAME,
                                              DTWAINAPI.DTWAIN_PT_DEFAULT,
                                              1,
                                              1,
                                              1,
                                              status)
            End If
        Finally
            api.DTWAIN_EnableMsgNotify(0)
            api.DTWAIN_SetCallback(Nothing, 0)
            api.DTWAIN_SysDestroy()
            GC.KeepAlive(notificationCallback)
        End Try
    End Sub
End Module
```