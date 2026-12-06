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
            api.DTWAIN_SetCallback(notificationCallback, 0)
            api.DTWAIN_EnableMsgNotify(1)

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
