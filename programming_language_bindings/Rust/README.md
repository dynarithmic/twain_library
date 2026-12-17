Please note:
1) The language binding for Rust will only support the following DTWAIN DLL's loaded at runtime:

```plaintext
dtwain32u.dll
dtwain32ud.dll
dtwain64u.dll
dtwain64ud.dll
```

Basically, only the Unicode versions of DTWAIN are compatible with the Rust language binding.  Usage of the ANSI DLL's (dtwain32.dll, dtwain64.dll, etc.) will result in some DTWAIN function calls 
failing that handle string parameters.

2) The following dependency must be added to the Cargo.toml file:

```plaintext
[dependencies]
libloading = "0.9.0"
```
----

Here is a Rust example using  [dtwainapi.rs](https://github.com/dynarithmic/twain_library/tree/master/programming_language_bindings/Rust) file that defines the DTWAIN constants and functions.  

The program gives an example of:

- Selecting a TWAIN device installed on your system 
- Setting up a callback to process DTWAIN notifications when acquiring images
- Gets the values for the ICAPPIXELTYPE capability
- Displaying a list of all the capabilities available to the device
- Acquiring from the TWAIN device and saved as a BMP image.

```cpp
use std::ptr;
use std::mem;
use std::ffi::{c_char, CStr, CString, c_void};

use libloading::{Library};
use std::cell::Cell;
use dtwainapi::{Dtwaincallbacktype, Dtwaincallbackreturntype};

type NameLookup = unsafe extern "system" fn(i32, i32, *mut c_char, i32) -> i32;

thread_local! {
    static NAME_LOOKUP: Cell<Option<NameLookup>> = Cell::new(None);
}

extern "system" fn notification_callback(
    w_param: Dtwaincallbacktype,
    _l_param: Dtwaincallbacktype,
    _user_data: Dtwaincallbacktype,
) -> Dtwaincallbackreturntype {
    // Do not allow a Rust panic to cross the native callback boundary.
    let _ = std::panic::catch_unwind(|| {
        let mut buffer = [0u8; 256];
        NAME_LOOKUP.with(|lookup| {
            if let Some(func) = lookup.get() {
                unsafe { func(DTwainAPI::DTWAIN_CONSTANT_DTWAIN_TN,
                              w_param as i32, buffer.as_mut_ptr() as *mut c_char, 256); }
            }
        });
        let end = buffer.iter().position(|&b| b == 0).unwrap_or(buffer.len());
        let name = String::from_utf8_lossy(&buffer[..end]);
        let name = if name.is_empty() { "DTWAIN internal notification" } else { name.as_ref() };
        println!("{} ({})", name, w_param);
    });
    1
}
use crate::dtwainapi::DTwainAPI;

mod dtwainapi;
mod twain_constants;

pub fn main() -> Result<(), Box<dyn std::error::Error>>{
    // Load the DTWAIN library (make sure "dtwain32u.dll" or "dtwain64u.dll" is accessible)
    // You can use a full pathname here also, to ensure rust finds the dll

    // Check for the rust environment, and load the Unicode 64-bit or 32-bit DLL
    let mut library_name = "dtwain64u.dll";
    if mem::size_of::<*const u8>() == 4  // 32-bit
    {
        library_name = "dtwain32u.dll";
    }

    // Load the library and resolve all the function pointers
    let library = unsafe { Library::new(library_name)? };
    let api_func = dtwainapi::DTwainAPI::new(&library).unwrap();

    // Initialize DTWAIN
    let lookup: NameLookup = unsafe { *library.get::<NameLookup>(b"DTWAIN_GetTwainNameFromConstantA\0")? };
    api_func.DTWAIN_SysInitialize();
    NAME_LOOKUP.with(|slot| slot.set(Some(lookup)));
    api_func.DTWAIN_SetCallback(Some(notification_callback), 0);
    api_func.DTWAIN_EnableMsgNotify(1);

    // Select a TWAIN source.  Note that instead of the usual Select Source dialog,
    // we use the specialized "Select Source" dialog that center's itself on the screen,
    // plus allows us to title the dialog as "Rust demo"
    let mut c_string = CString:: new("Rust demo").unwrap();
    let twain_source = api_func.DTWAIN_SelectSource2A(ptr::null(), c_string.as_ptr(),
                                                      0, 0, DTwainAPI::DTWAIN_DLG_CENTER_CURRENT_MONITOR
                                                          | DTwainAPI::DTWAIN_DLG_SORTNAMES | DTwainAPI::DTWAIN_DLG_HIGHLIGHTFIRST);

    // If a source was selected, display the name
    if twain_source.is_null()
    {
        println!("No source selected");
    }
    else
    {
        unsafe
        {
            // Display the product name.
            // Note we use the helper function allocate_ansi_buffer to allocate a char buffer
            // that the DLL function can work with.
            let char_buffer = dtwainapi::DTwainAPI::allocate_ansi_buffer(256);
            api_func.DTWAIN_GetSourceProductNameA(twain_source, char_buffer, 256);

            // Get a Rust string from the allocated buffer and display the results
            let actual_prodname = String::from(CStr::from_ptr(char_buffer as *const c_char).to_str().unwrap());
            println!("The name of the selected source is: {}", actual_prodname);


            /* Example usage of DTWAIN_ARRAY:
             Get the device capabilities supported by the device */

            /* We will use the Ex2 version of DTWAIN_EnumSupportedCaps, since it
               is easier to handle the returned DTWAIN_ARRAY.
             */
            let allcaps = api_func.DTWAIN_EnumSupportedCapsEx2(twain_source);

            // Get the number of items in the array
            let arrcount = api_func.DTWAIN_ArrayGetCount(allcaps);
            println!("There are {} device capabilities", arrcount);

            // print each capability
            let mut long_val : i32 = 0;
            let ptr: *mut i32 = &mut long_val;
            for i in 0..arrcount
            {
                api_func.DTWAIN_ArrayGetAtLong(allcaps, i, ptr);
                api_func.DTWAIN_GetNameFromCapA( long_val, char_buffer, 256);
                let actual_capname = String::from(CStr::from_ptr(char_buffer as *const c_char).to_str().unwrap());
                println!("Capability {}: {}  Value: {}", i + 1, actual_capname, long_val);
            }

            // Get the pixel types by calling DTWAIN_GetCapValues()
            let mut cap_array = ptr::null_mut();
            api_func.DTWAIN_GetCapValues(twain_source, DTwainAPI::DTWAIN_CV_ICAPPIXELTYPE,                                              DTwainAPI::DTWAIN_CAPGET, &mut cap_array as *mut *mut c_void);

            // Print out the pixel types
            let pixel_count = api_func.DTWAIN_ArrayGetCount(cap_array);
            let ptr2: *mut i32 = &mut long_val;
            for i in 0..pixel_count
            {
                api_func.DTWAIN_ArrayGetAtLong(cap_array, i, ptr2);
                println!("pixel type is: {}", long_val);
            }

            // Destroy the DTWAIN_ARRAYs
            api_func.DTWAIN_ArrayDestroy(allcaps);
            api_func.DTWAIN_ArrayDestroy(cap_array);

            // Now acquire to a bmp file
            c_string = CString::new("rust.bmp").unwrap();
            api_func.DTWAIN_AcquireFileA(twain_source, c_string.as_ptr(), DTwainAPI::DTWAIN_BMP, DTwainAPI::DTWAIN_USELONGNAME, DTwainAPI::DTWAIN_PT_DEFAULT, 1, 1, 1, ptr::null_mut());
        }
    }

    // Disable and unregister notifications before shutting down DTWAIN.
    api_func.DTWAIN_EnableMsgNotify(0);
    api_func.DTWAIN_SetCallback(None, 0);
    NAME_LOOKUP.with(|slot| slot.set(None));
    api_func.DTWAIN_SysDestroy();
    Ok(())
}
```
