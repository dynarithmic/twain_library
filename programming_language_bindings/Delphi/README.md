For Delphi, the DTWAIN DLL must be located where the [Windows DLL search logic](https://learn.microsoft.com/en-us/windows/win32/dlls/dynamic-link-library-search-order) will be used to find DLL's (which in simpler terms means that the DTWAIN DLL can be placed in the current executable directory, or a directory specified by the system PATH environment variable).  

You must add to your Delphi project one of the unit files below, depending on the DTWAIN DLL and whether to use the Unicode version of the library:

| Delphi unit file name       | Application type and DTWAIN DLL runtime       |
|----------------|----------------|
| dtwain32.pas | 32-bit ANSI using dtwain32.dll |
| dtwain32d.pas | 32-bit Debug ANSI using dtwain32d.dll |
| dtwain32u.pas | 32-bit Unicode using dtwain32u.dll |
| dtwain32ud.pas | 32-bit Debug Unicode using dtwain32ud.dll |
| dtwain64.pas | 64-bit ANSI using dtwain64.dll |
| dtwain64d.pas | 64-bit Debug ANSI using dtwain64d.dll |
| dtwain64u.pas | 64-bit Unicode using dtwain64u.dll |
| dtwain64ud.pas | 64-bit Debug Unicode using dtwain64ud.dll |

----

Here is a Delphi example of

- Selecting a TWAIN device installed on your system 
- Displaying a list of all the capabilities available to the device
- Setting up a callback (DTWAIN notification processor) that is invoked when acquiring images
- Acquiring from the TWAIN device and save to a BMP image
- Display the saved image in the Image control

The example uses `dtwain32u.pas` unit, thus dtwain32u.dll will be the DTWAIN DLL that is going to be loaded by Delphi:

```vbnet
unit dtwexam1;
{ Illustrates a simple Native mode acquisition using the DTWAIN library.
   The application will allow DTWAIN to control the message loop }
interface

uses
  Windows, Messages, SysUtils, Classes, Graphics, Controls, Forms, Dialogs,
  Menus, dtwain32u, ExtCtrls, Clipbrd;

type
  TForm1 = class(TForm)
    MainMenu1: TMainMenu;
    Image1: TImage;
    procedure RetrieveDib(Sender: TObject);
    procedure ExitApp(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  Form1: TForm1;

implementation

{ Set up console window }
procedure InitializeConsole;
begin
  if AllocConsole then
  begin
    AssignFile(Output, 'CONOUT$');
    Rewrite(Output);
    SetConsoleTitle('DTWAIN Notifications');
  end;
end;

{ Simple callback that displays DTWAIN notification code }
function TwainCallbackProc(wParam: WPARAM;
                           lParam: LPARAM;
                           UserData: LongInt): LRESULT; stdcall;
var
  Buffer: array[0..255] of WideChar;
  NotificationName: string;
begin
  FillChar(Buffer, SizeOf(Buffer), 0);

  DTWAIN_GetTwainNameFromConstant(DTWAIN_CONSTANT_DTWAIN_TN, LongInt(wParam),
                                  @Buffer[0],Length(Buffer));

  NotificationName := string(PWideChar(@Buffer[0]));

  if NotificationName = '' then
    NotificationName := 'DTWAIN internal notification';

  WriteLn(NotificationName, ' (', wParam, ')');
  Flush(Output);

  Result := 1;
end;

{$R *.DFM}
procedure TForm1.RetrieveDib(Sender: TObject);

var
   SelectedSource: DTWAIN_SOURCE;
   ErrStatus: LONG;
   AcquisitionArray: DWORD;
   SourceName, SourceDetails: DTWAIN_TSTRING;
   NumChars: LONG;
   RetCode : BOOL;
   PageCount : LONG;
begin
   { Check for Twain availability }
   if (DTWAIN_IsTwainAvailable <> 0) then
   begin
      { Initialize DTWAIN }
      if (DTWAIN_SysInitialize <> 0) then
      begin
           InitializeConsole;
           SelectedSource := DTWAIN_SelectSource2(0, 'Select Source',0,0, DTWAIN_DLG_CENTER_CURRENT_MONITOR Or DTWAIN_DLG_SORTNAMES Or DTWAIN_DLG_HIGHLIGHTFIRST);
           if SelectedSource <> 0 then
           begin

              { Set up DTWAIN callback for notifications }
              DTWAIN_EnableMsgNotify(1);
              DTWAIN_SetCallback(@TwainCallbackProc, 0);

              { Open the source }
              DTWAIN_OpenSource(SelectedSource);

              { Acquire a BMP image }
              RetCode := DTWAIN_AcquireFile(
                          SelectedSource,    { the Source }
                          'test.bmp',        { File name to save }
                          DTWAIN_BMP,        { Image format }
                          DTWAIN_USELONGNAME, { File action constants }
                          DTWAIN_PT_DEFAULT, { default pixel type }
                          DTWAIN_ACQUIREALL, { get all documents }
                          1,              { show the UI }
                          1,              { close Source when done }
                          @ErrStatus);    { Error status }

              if (RetCode = 0) then
              begin
                  { didn't work }
                  Application.MessageBox('TWAIN Acquisition Failed!',
                                         'Twain Error', MB_ICONSTOP );
              end
              else
              begin
                  PageCount := DTWAIN_GetFileSavePageCount(SelectedSource);
                  if (PageCount = 0) then
                  begin
                    { user canceled or no page acquired }
                    Application.MessageBox('User canceled acquisition',
                                         'Twain Information', MB_ICONSTOP );
                  end
                  else
                  begin
                    { display image }
                    Image1.Picture.LoadFromFile('test.bmp');
                  end;
              end;
           end;
           { close all sources, sessions, and DTWAIN itself }
           DTWAIN_SysDestroy();
           CloseFile(Output);
           FreeConsole;
      end
   end
end;

procedure TForm1.ExitApp(Sender: TObject);
begin
     Application.Terminate;
end;
end.
```
