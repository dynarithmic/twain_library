Here is an XBase++ example using the  [dtwain32.ch](https://github.com/dynarithmic/twain_library/tree/master/programming_language_bindings/Alaska_XBase++) interface file that defines the DTWAIN constants.  

----

The demo program below gives an example of:

- Selecting a TWAIN device installed on your system 
- Setting up a callback to process DTWAIN notifications when acquiring images
- Displaying a list of all the capabilities available to the device
- Acquiring from the TWAIN device and saved as a BMP image.

Note that the example loads `DTWAIN32.DLL` in the call to `DLLLoad`.  If your application is a 32-bit Unicode application, you should load `DTWAIN32U.DLL`.  

If your application is 64-bit, instead of `DTWAIN32.DLL`, this would be `DTWAIN64U.DLL` or `DTWAIN64.DLL` (the first being Unicode, while the latter being ANSI):


```cpp
#include "Common.ch"
#include "dtwain32.ch"
#include "dll.ch"

STATIC snDtwainHandle

// Typed declaration for the retained native callback.
EXTERN STDCALL UINTEGER DTWAIN_SetCallback( oCallback AS ACALLBACK, ;
                                           nUserData AS LONG ) IN DTWAIN32.DLL

PROCEDURE Main
  LOCAL TwainSource, nDLLHandle, TwainOK, status, fileOption
  LOCAL cBuffer := Space(260)
  LOCAL capArray := nil
  LOCAL capCount, i
  LOCAL capValue := 0
  LOCAL strLength := 0
  LOCAL numCapCount := 0
  LOCAL oCallback

  fileOption := DTWAIN_USENATIVE + DTWAIN_USELONGNAME
  status := 0

  // Load the DTWAIN DLL
  nDLLHandle := DllLoad( "DTWAIN32.DLL" )
  snDtwainHandle := nDLLHandle

  // Check if TWAIN is available
  TwainOK := DLLCall( nDLLHandle, DLL_STDCALL, "DTWAIN_IsTwainAvailable" )

  IF TwainOK == 1
       // Initialize DTWAIN
      DLLCall ( nDLLHandle, DLL_STDCALL, "DTWAIN_SysInitialize" )

      // Register the notification callback (Xbase++ 3.0 lifecycle).
      oCallback := DllCallback():new( "TwainNotification", ;
                    DLL_STDCALL + DLL_TYPE_INT32, ;
                    DLL_TYPE_UINT32, DLL_TYPE_INT32, DLL_TYPE_INT32 )
      oCallback:create()
      DTWAIN_SetCallback( oCallback, 0 )
      DLLCall( nDLLHandle, DLL_STDCALL, "DTWAIN_EnableMsgNotify", 1 )

      // Select a TWAIN Source
      TwainSource := DLLCall( nDLLHandle, DLL_STDCALL, "DTWAIN_SelectSource2", 0, ;
                              NIL, 0, 0, DTWAIN_DLG_CENTER_SCREEN )

      IF  TwainSource <> 0
            // Display the name of the selected TWAIN source
            DLLCall (nDLLHandle, DLL_STDCALL, "DTWAIN_GetSourceProductName", TwainSource, ;
                       @cBuffer, 260)
            ? "The product name of the selected TWAIN source is ", PadL(cBuffer, 32)

            // Get the device capabilities of the selected source
            capArray := DLLCall (nDLLHandle, DLL_STDCALL, "DTWAIN_EnumSupportedCapsEx2", TwainSource)

            // Get the count of the number of items in the array
            capCount :=  DLLCall (nDLLHandle, DLL_STDCALL, "DTWAIN_ArrayGetCount", capArray)
            ? "There are ", capCount, " capabilities defined for the selected TWAIN source"
            ? "We will scroll through the names, 20 capabilities at a time"

            // Loop and list each capability
            FOR i := 1 TO capCount
               cBuffer := PadR( cBuffer, 256, )
               DLLCall (nDLLHandle, DLL_STDCALL, "DTWAIN_ArrayGetAtLong", capArray, i-1, @capValue)
               strLength := DLLCall (nDLLHandle, DLL_STDCALL, "DTWAIN_GetNameFromCap", capValue, @cBuffer, 260)
               cBuffer := Left( cBuffer, strLength )
               ? "Capability", i, ":", cBuffer, " Value: ", capValue
               numCapCount := numCapCount + 1
               IF numCapCount % 20 = 0
                  ? "Press any key ..."
                  Inkey(0)
               ENDIF
            NEXT

            // Destroy the DTWAIN_ARRAY
            DLLCall (nDLLHandle, DLL_STDCALL, "DTWAIN_ArrayDestroy", capArray)

            // Acquire a file
            ? "Now starting the acquisition process ..."
            DLLCall ( nDLLHandle, DLL_STDCALL, "DTWAIN_AcquireFile", TwainSource, ;
                      "Test.bmp", DTWAIN_BMP, fileOption, DTWAIN_PT_DEFAULT, 1, 1, 1, @status )
      ENDIF

      // Disable notifications and release the callback.
      DLLCall( nDLLHandle, DLL_STDCALL, "DTWAIN_EnableMsgNotify", 0 )
      DLLCall( nDLLHandle, DLL_STDCALL, "DTWAIN_SetCallback", 0, 0 )
      oCallback:destroy()

      // Uninitialize DTWAIN
      DLLCall( nDLLHandle, DLL_STDCALL, "DTWAIN_SysDestroy" )
  ENDIF

   // Unload the DLL
   DLLUnload( nDLLHandle )
   snDtwainHandle := NIL
   ? ""
   ? "Press any key to exit..."
   Inkey(0)
RETURN


// Native notification callback.  The DLL remains loaded by Main.
FUNCTION TwainNotification( nWParam, nLParam, nUserData )
  LOCAL cBuffer := Space(256)
  LOCAL nLength, nZero
  LOCAL cName := ""

  nLength := DLLCall( snDtwainHandle, DLL_STDCALL, ;
                     "DTWAIN_GetTwainNameFromConstantA", ;
                     DTWAIN_CONSTANT_DTWAIN_TN, nWParam, @cBuffer, 256 )
  IF nLength > 0
     nZero := At( Chr(0), cBuffer )
     IF nZero > 0
        cBuffer := Left( cBuffer, nZero - 1 )
     ENDIF
     cName := AllTrim( cBuffer )
  ENDIF
  IF Empty( cName )
     cName := "DTWAIN internal notification"
  ENDIF
  ? cName + " (" + AllTrim( Str(nWParam) ) + ")"
RETURN 1
```


