# Using DTWAIN with Delphi

DTWAIN provides Delphi language bindings for developing 32-bit and 64-bit TWAIN applications using either the ANSI or Unicode versions of the DTWAIN DLL.

Two methods of loading the DTWAIN DLL are supported:

- **Dynamic loading (recommended for new applications)**
- Implicit loading (traditional method)

The Delphi demonstration program supports both loading methods using conditional compilation.

## Dynamic Loading (Recommended)

The `dtwain_dynamic.pas` unit is the recommended binding for new Delphi applications.

Unlike the traditional implicit bindings, `dtwain_dynamic.pas` supports all eight versions of the DTWAIN DLL using a single Delphi unit.

The advantages of using the dynamic binding include:

- A single binding file for both 32-bit and 64-bit applications.
- Support for ANSI and Unicode versions of DTWAIN.
- Support for release and debug versions of DTWAIN.
- The ability to specify the directory containing the DTWAIN DLL.
- The ability to handle DLL loading failures using Delphi exception handling.
- The ability to load and unload the DTWAIN DLL when required by the application.

### Basic Example

Add `dtwain_dynamic.pas` to your Delphi project and include the unit in the `uses` section.

```pascal
uses
  System.SysUtils,
  dtwain_dynamic;
```

The following example illustrates how to load, initialize, and shut down DTWAIN:

```pascal
var
  API: TDTWAINAPI;
  DLLName: string;
begin
{$IFDEF WIN64}
  DLLName := 'dtwain64u.dll';
{$ELSE}
  DLLName := 'dtwain32u.dll';
{$ENDIF}

  API := TDTWAINAPI.Create(DLLName);
  try
    if API.DTWAIN_SysInitialize() <> 0 then
    begin
      try
        // Make DTWAIN API calls here.
      finally
        API.DTWAIN_SysDestroy();
      end;
    end;
  finally
    API.Free;
  end;
end;
```

The `TDTWAINAPI` constructor loads the specified DTWAIN DLL and obtains the addresses of the DTWAIN API functions.

The destructor unloads the DLL.

Note that the application is responsible for calling `DTWAIN_SysInitialize()` and `DTWAIN_SysDestroy()`.

### Loading DTWAIN from a Specific Directory

The dynamic binding allows the programmer to specify the location of the DTWAIN DLL.

For example:

```pascal
DLLName := IncludeTrailingPathDelimiter(
    'C:\MyApplication\DTWAIN') + DLLName;

API := TDTWAINAPI.Create(DLLName);
```

Alternatively, the DLL may be loaded from a directory relative to the application's executable:

```pascal
DLLName := ExtractFilePath(ParamStr(0)) +
           'DTWAIN\' + DLLName;

API := TDTWAINAPI.Create(DLLName);
```

This allows applications to maintain their own installation of DTWAIN without relying on the Windows DLL search path to locate the DTWAIN DLL itself.

### ANSI and Unicode Support

By default, `dtwain_dynamic.pas` uses the Unicode interface to DTWAIN.

To use the ANSI interface, define the conditional compilation symbol `DTWAIN_ANSI` in the Delphi project options.

The DLL loaded by the application must match both the architecture and character encoding of the compiled application.

Although the DLL is loaded dynamically, the ANSI or Unicode interface is determined at compile time.

## Implicit Loading

The traditional Delphi bindings continue to be provided for existing applications and for programmers who prefer implicit DLL loading.

When using implicit loading, the appropriate Delphi unit must be included in the project.

| Delphi Unit | DTWAIN DLL | Architecture | Character Encoding | Build |
|---|---|---|---|---|
| `dtwain32.pas` | `dtwain32.dll` | 32-bit | ANSI | Release |
| `dtwain32d.pas` | `dtwain32d.dll` | 32-bit | ANSI | Debug |
| `dtwain32u.pas` | `dtwain32u.dll` | 32-bit | Unicode | Release |
| `dtwain32ud.pas` | `dtwain32ud.dll` | 32-bit | Unicode | Debug |
| `dtwain64.pas` | `dtwain64.dll` | 64-bit | ANSI | Release |
| `dtwain64d.pas` | `dtwain64d.dll` | 64-bit | ANSI | Debug |
| `dtwain64u.pas` | `dtwain64u.dll` | 64-bit | Unicode | Release |
| `dtwain64ud.pas` | `dtwain64ud.dll` | 64-bit | Unicode | Debug |

For example, a 64-bit Delphi application using the Unicode release version of DTWAIN would include the following unit:

```pascal
uses
  dtwain64u;
```

The DTWAIN API functions can then be called directly without creating a `TDTWAINAPI` object.

When using implicit loading, the DTWAIN DLL must be available to Windows when the application starts.

Existing applications using the implicit bindings are not required to migrate to the dynamic binding.

## Delphi Demonstration Program

The Delphi demonstration program, `DelphiDemo.dpr`, demonstrates basic usage of the DTWAIN API, including:

- Initializing DTWAIN.
- Selecting a TWAIN device.
- Displaying the device's capability list.
- Acquiring images from the selected device.
- Receiving DTWAIN notifications through a callback function.
- Displaying the names and numeric values of DTWAIN notifications.
- Shutting down DTWAIN.

The same demonstration program supports all eight DTWAIN DLL variants using either implicit or dynamic loading.

### Conditional Compilation Symbols

The demonstration program uses the following conditional compilation symbols:

| Symbol | If Defined | If Not Defined |
|---|---|---|
| `DTWAIN_DYNAMIC` | Dynamic loading | Implicit loading |
| `DTWAIN_ANSI` | ANSI DLL | Unicode DLL |
| `DTWAIN_DEBUG` | Debug DLL | Release DLL |

These symbols can be specified in the Delphi IDE under:

**Project → Options → Delphi Compiler → Conditional defines**

The architecture of the application is determined automatically by the selected Delphi target platform (Win32 or Win64).

If none of the conditional compilation symbols are defined, the demonstration program uses implicit loading with the Unicode release version of DTWAIN.

### Example Configurations

| Target Platform | Conditional Defines | DLL Loaded |
|---|---|---|
| Win32 | None | `dtwain32u.dll` |
| Win64 | None | `dtwain64u.dll` |
| Win32 | `DTWAIN_DYNAMIC` | `dtwain32u.dll` |
| Win64 | `DTWAIN_DYNAMIC` | `dtwain64u.dll` |
| Win32 | `DTWAIN_ANSI` | `dtwain32.dll` |
| Win64 | `DTWAIN_DYNAMIC;DTWAIN_ANSI` | `dtwain64.dll` |
| Win32 | `DTWAIN_DEBUG` | `dtwain32ud.dll` |
| Win64 | `DTWAIN_DYNAMIC;DTWAIN_DEBUG` | `dtwain64ud.dll` |
| Win32 | `DTWAIN_ANSI;DTWAIN_DEBUG` | `dtwain32d.dll` |
| Win64 | `DTWAIN_DYNAMIC;DTWAIN_ANSI;DTWAIN_DEBUG` | `dtwain64d.dll` |

A total of 16 configurations are supported by the same demonstration program.

Note that `DTWAIN_DEBUG` selects the debug version of the DTWAIN DLL independently of whether the Delphi application itself is compiled using a Debug or Release configuration.

## Writing ANSI and Unicode Compatible Applications

The Delphi bindings provide the following character-dependent type definitions:

| Type | ANSI | Unicode |
|---|---|---|
| `DTWAIN_TCHAR` | `AnsiChar` | `WideChar` |
| `DTWAIN_TCHARPTR` | `PAnsiChar` | `PWideChar` |
| `DTWAIN_TSTRING` | `AnsiString` | `WideString` |

Using these types allows applications to support both ANSI and Unicode versions of DTWAIN without requiring separate implementations of character-handling code.

For example, a character buffer can be declared as follows:

```pascal
var
  Buffer: array[0..255] of DTWAIN_TCHAR;
```

The contents of the buffer can be converted to a Delphi string using:

```pascal
NotificationName := string(DTWAIN_TCHARPTR(@Buffer[0]));
```

The demonstration program uses these types when retrieving the names of DTWAIN notifications.

## Downloading DTWAIN

The DTWAIN DLLs and associated files are available from the [DTWAIN Releases page](https://github.com/dynarithmic/twain_library/releases/latest).

Download the appropriate distribution for your application's target architecture.

For additional information concerning the DTWAIN API, visit the [Dynarithmic Software website](https://www.dynarithmic.com/).

## Recommendations

For new Delphi applications, use `dtwain_dynamic.pas` with the Unicode release version of the DTWAIN DLL unless there is a specific requirement to use another version.

The traditional implicit bindings remain available and supported for existing applications and for programmers who prefer implicit DLL loading.