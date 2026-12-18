program delphidemo;

{ Define DTWAIN_DYNAMIC in project options for explicit loading.
  Otherwise use the architecture-specific implicit binding.
  Define DTWAIN_ANSI in project options for ANSI; Unicode is the default.
  Define DTWAIN_DEBUG in project options for debug DLLs; release is the default. }

{$APPTYPE CONSOLE}

uses
  System.SysUtils,
  Windows,
  Messages,
{$IFDEF DTWAIN_DYNAMIC}
  dtwain_dynamic;
{$ELSE}
  {$IFDEF WIN64}
    {$IFDEF DTWAIN_ANSI}
      {$IFDEF DTWAIN_DEBUG}
        dtwain64d;
      {$ELSE}
        dtwain64;
      {$ENDIF}
    {$ELSE}
      {$IFDEF DTWAIN_DEBUG}
        dtwain64ud;
      {$ELSE}
        dtwain64u;
      {$ENDIF}
    {$ENDIF}
  {$ELSE}
    {$IFDEF DTWAIN_ANSI}
      {$IFDEF DTWAIN_DEBUG}
        dtwain32d;
      {$ELSE}
        dtwain32;
      {$ENDIF}
    {$ELSE}
      {$IFDEF DTWAIN_DEBUG}
        dtwain32ud;
      {$ELSE}
        dtwain32u;
      {$ENDIF}
    {$ENDIF}
  {$ENDIF}
{$ENDIF}

var
{$IFDEF DTWAIN_DYNAMIC}
  API: TDTWAINAPI;
  DLLName: string;
{$ENDIF}
  SelectedSource: DTWAIN_SOURCE;
  ErrStatus: LONG;
  PageCount : LONG;
  RetCode : BOOL;
  Buffer: array[0..255] of WideChar;

  procedure InitializeConsole;
  begin
    if AllocConsole then
    begin
      AssignFile(Output, 'CONOUT$');
      Rewrite(Output);
      SetConsoleTitle('DTWAIN Notifications');
    end;
  end;

  function TwainCallbackProc(wParam: WPARAM;
                             lParam: LPARAM;
                             UserData: Int64): LRESULT; stdcall;
  var
    Buffer: array[0..255] of DTWAIN_TCHAR;
    NotificationName: string;
  begin
    FillChar(Buffer, SizeOf(Buffer), 0);

    {$IFDEF DTWAIN_DYNAMIC}
    with TDTWAINAPI(Pointer(NativeInt(UserData))) do
    {$ENDIF}
    DTWAIN_GetTwainNameFromConstant(
      DTWAIN_CONSTANT_DTWAIN_TN,
      LongInt(wParam),
      @Buffer[0],
      Length(Buffer));

    NotificationName := string(DTWAIN_TCHARPTR(@Buffer[0]));

    if NotificationName = '' then
      NotificationName := 'DTWAIN internal notification';

    WriteLn(NotificationName, ' (', wParam, ')');
    Flush(Output);

    Result := 1;
  end;

begin
  try
    {$IFDEF DTWAIN_DYNAMIC}
    {$IFDEF WIN64}
    DLLName := 'dtwain64';
    {$ELSE}
    DLLName := 'dtwain32';
    {$ENDIF}

    {$IFNDEF DTWAIN_ANSI}
    DLLName := DLLName + 'u';
    {$ENDIF}
    {$IFDEF DTWAIN_DEBUG}
    DLLName := DLLName + 'd';
    {$ENDIF}
    DLLName := DLLName + '.dll';

    // Optional: Specify the directory containing the DTWAIN DLL.
    // Example:
    // DLLName := IncludeTrailingPathDelimiter('C:\MyDTWAIN') + DLLName;

    WriteLn('Loading ', DLLName, '...');

    API := TDTWAINAPI.Create(DLLName);

    try
      WriteLn('DTWAIN DLL successfully loaded.');
      with API do
    {$ENDIF}
    begin
      if DTWAIN_SysInitialize() = 0 then
        raise Exception.Create('DTWAIN initialization failed.');

      try
        InitializeConsole;
        SelectedSource := DTWAIN_SelectSource2(0,
                           nil, 0, 0,
                           DTWAIN_DLG_CENTER_CURRENT_MONITOR Or
                           DTWAIN_DLG_SORTNAMES Or DTWAIN_DLG_HIGHLIGHTFIRST);
        if SelectedSource <> 0 then
        begin
          {$IFDEF DTWAIN_DYNAMIC}
          DTWAIN_SetCallback64(@TwainCallbackProc, Int64(NativeInt(API)));
          {$ELSE}
          DTWAIN_SetCallback64(@TwainCallbackProc, 0);
          {$ENDIF}
          try
            DTWAIN_EnableMsgNotify(1);

          RetCode := DTWAIN_AcquireFile(
                      SelectedSource,    { the Source }
                      DTWAIN_TCHARPTR(DTWAIN_TSTRING('test.bmp')),        { File name to save }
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
            WriteLn('TWAIN Acquisition Failed!')
           end
           else
           begin
              PageCount := DTWAIN_GetFileSavePageCount(SelectedSource);
              if (PageCount = 0) then
              begin
                { user canceled or no page acquired }
                WriteLn('User canceled acquisition');
              end
           end;
          finally
            DTWAIN_EnableMsgNotify(0);
            DTWAIN_SetCallback64(nil, 0);
          end;
        end
        else
        begin
          WriteLn('No source selected.');
          ErrStatus := DTWAIN_GetLastError();
          FillChar(Buffer, SizeOf(Buffer), 0);
          DTWAIN_GetErrorStringW(ErrStatus, @Buffer[0], Length(Buffer));
          WriteLn(Buffer);
        end

      finally
        DTWAIN_SysDestroy();
        WriteLn('DTWAIN shut down.');
      end;
    end;
    {$IFDEF DTWAIN_DYNAMIC}
    finally
      API.Free;
      WriteLn('DTWAIN DLL unloaded.');
    end;
    {$ENDIF}

  except
    on E: Exception do
      WriteLn(E.ClassName, ': ', E.Message);
  end;

  WriteLn;
  WriteLn('Press Enter to exit...');
  ReadLn;
end.

