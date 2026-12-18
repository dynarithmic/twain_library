// Example1.c : Acquires an image from a TWAIN Source
//
#ifdef _MSC_VER
    #define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#include <windowsx.h>
#include "dtwdemo.h"
#include "dtwain.h"
#include "dibdisplay.h"
#include <tchar.h>
#include <stdio.h>
#include <io.h>
#include "SourceProperties.h"
#define MAX_LOADSTRING 100
#ifdef _WIN64
    #define TWAINDLLS TWAINDLL_VERSION2
#else
    #define TWAINDLLS TWAINDLL_VERSION1 " or 32-bit " TWAINDLL_VERSION2
#endif
// Global Variables:
HINSTANCE hInst;                                // current instance
TCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
TCHAR szWindowClass[MAX_LOADSTRING];            // The title bar text
char szBarCodeText[500000];

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK DisplayOptionsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
void ReloadCustomStrings();

// Global Variables
DTWAIN_SOURCE g_CurrentSource=NULL;
DTWAIN_SOURCE g_NamedSource=NULL;
HWND          g_hWnd;
HMENU         g_Menu;
HINSTANCE     g_hInstance;
DTWAIN_ARRAY  g_AcquireArray;
LONG          g_FileType;
TCHAR         g_FileName[256];
int           g_LogType;
TCHAR         g_LogFileName[MAX_PATH];
LRESULT       g_StampPages;

// resource texts
wchar_t errorText[100];
wchar_t infoText[100];
wchar_t blankNameText[100];
wchar_t imagesAcquiredText[100];
wchar_t blankPageDiscardedText[100];
wchar_t imagePageSaveErrorText[100];
wchar_t imageFileSaveErrorText[100];
wchar_t imageBarCodesErrorText[100];
wchar_t sourceAcquiringErrorText[100];

void SelectTheSource(int nWhich);
void EnableSourceItems(BOOL bEnable);
void EnableSelectSourceItems(BOOL bEnable);
void EnableAllMenuItems(BOOL bEnable);
void EnableBarcodeMenuItem(DTWAIN_SOURCE source);
DTWAIN_SOURCE DisplayGetNameDlg(LONG* result);
DTWAIN_SOURCE DisplayCustomDlg(LONG* result);
void DisplaySourceProps();
void SetCaptionToSourceName();
void AcquireNative();
void AcquireBuffered();
void AcquireFile(BOOL bUseSource, LONG resourceId, LONG fileType);
void ToggleCheckedItem(UINT resId);
BOOL GetToggleMenuState(UINT resID);
void DisplayLoggingOptions();
void LoadLanguage(int message);
void LoadLanguageStrings(LPCTSTR szLang);
void DisplayCustomLangDlg();
void EnableFileXFerMenuItems(DTWAIN_SOURCE source, BOOL bEnable);
void SetUpAcquire();
void DisplayBlankThresholdOptions();
void DisableFileXFerSubItems();
BOOL IsAcquirePDFEncrypted(int PDFType);
BOOL IsAcquirePDF(int PDFType);
void DisplayOptions();

INT_PTR DisplayGetFileNameDlg();
INT_PTR DisplayPDFOptionsDlg(BOOL bUseEncryption);

LRESULT CALLBACK EnterCustomLangNameProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

BOOL bPageOK;
LONG nMajorVer, nMinorVer, nDTwainType;

void WaitLoop();
extern DWORD DIBHeight(LPSTR);

// if the following line doesn't compile, please change LONG_PTR to LONG
LRESULT CALLBACK TwainCallbackProc(WPARAM wParam, LPARAM lParam, LONG_PTR UserData);

// Dialog functions
LRESULT CALLBACK EnterSourceNameProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DisplayCustomSelectProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DisplayBarCodeInfoProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DisplayAcquireSettingsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DisplayLoggingProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DisplayBlankThresholdProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK DisplayTestCapProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK EnterFileNameProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK PDFSettingsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
INT_PTR DisplayOneDibPage(HINSTANCE hInstance, HANDLE hDib, UINT resID, HWND wndHandle);
void PromptUserToCorrectJxlInstallation(LONG lastError);


// File types structure
typedef struct
{
    LPCTSTR fType;
    LONG DTWAINType;
    LPCTSTR defName;
} AllTypes ;

typedef struct
{
    char szPDFTitle[256];
    char szPDFSubject[256];
    char szPDFAuthor[256];
    char szPDFCreator[256];
    char szPDFKeywords[256];
    char szPDFProducer[256];
    char szPDFUserPass[256];
    char szPDFOwnerPass[256];
    BOOL bUseEncryption;
} PDFInfo;

PDFInfo AllPDFInfo;

typedef struct  
{
    LONG langID;
    LPCTSTR language;
} AllLanguages;

typedef struct
{
    UINT resourceId;
    int  dtwainType;
} AllFileTypes;

AllLanguages g_allLanguages[] = { {ID_LANGUAGE_ENGLISH               , _T("english")},
                                 {ID_LANGUAGE_FRENCH                , _T("french")},
                                 {ID_LANGUAGE_SPANISH               , _T("spanish")},
                                 {ID_LANGUAGE_ITALIAN               , _T("italian")},
                                 {ID_LANGUAGE_GERMAN                , _T("german")},
                                 {ID_LANGUAGE_GREEK                 , _T("greek")},
                                 {ID_LANGUAGE_DUTCH                 , _T("dutch")},
                                 {ID_LANGUAGE_RUSSIAN               , _T("russian")},
                                 {ID_LANGUAGE_ROMANIAN              , _T("romanian")},
                                 {ID_LANGUAGE_PORTUGUESE            , _T("portuguese")},
                                 {ID_LANGUAGE_SIMPLIFIEDCHINESE     , _T("simplified_chinese")},
                                 {ID_LANGUAGE_TRADITIONALCHINESE    , _T("traditional_chinese")},
                                 {ID_LANGUAGE_JAPANESE              , _T("japanese")},
                                 {ID_LANGUAGE_KOREAN                , _T("korean")},
                                 {ID_LANGUAGE_TURKISH               , _T("turkish")},
                                 {ID_LANGUAGE_CANTONESE             , _T("cantonese")},
                                };

AllFileTypes g_allDTWAINFileTypes[] = {
        {IDM_ACQUIREFILESOURCE_WINDOWSBMP, DTWAIN_FF_BMP},
        {IDM_ACQUIREFILESOURCE_JPEG, DTWAIN_FF_JFIF},
        {IDM_ACQUIREFILESOURCE_TIFF, DTWAIN_FF_TIFF },
        {IDM_ACQUIREFILESOURCE_TIFFMULTIPAGE, DTWAIN_FF_TIFFMULTI},
        {IDM_ACQUIREFILESOURCE_PNG, DTWAIN_FF_PNG},
        {IDM_ACQUIREFILESOURCE_PDF, DTWAIN_FF_PDF},
        {IDM_ACQUIREFILESOURCE_PDFA, DTWAIN_FF_PDFA},
        {IDM_ACQUIREFILESOURCE_PDFA2, DTWAIN_FF_PDFA2},
        {IDM_ACQUIREFILESOURCE_PDFRASTER, DTWAIN_FF_PDFRASTER},
        {IDM_ACQUIREFILESOURCE_FLASHPIX, DTWAIN_FF_FPX},
        {IDM_ACQUIREFILESOURCE_EXIF, DTWAIN_FF_EXIF},
        {IDM_ACQUIREFILESOURCE_SPIFF, DTWAIN_FF_SPIFF},
        {IDM_ACQUIREFILESOURCE_XBM, DTWAIN_FF_XBM},
        {IDM_ACQUIREFILESOURCE_PICT, DTWAIN_FF_PICT},
        {IDM_ACQUIREFILESOURCE_JP2, DTWAIN_FF_JP2},
        {IDM_ACQUIREFILESOURCE_JPX, DTWAIN_FF_JPX},
        {IDM_ACQUIREFILESOURCE_DEJAVU, DTWAIN_FF_DEJAVU},
        {IDM_ACQUIREFILE_BIGTIFF_NOCOMPRESSION  ,  DTWAIN_BIGTIFFNONEMULTI },
        {IDM_ACQUIREFILE_BIGTIFF_GROUP3         ,  DTWAIN_BIGTIFFG3MULTI },
        {IDM_ACQUIREFILE_BIGTIFF_GROUP4         ,  DTWAIN_BIGTIFFG4MULTI },
        {IDM_ACQUIREFILE_BIGTIFF_FLATE          ,  DTWAIN_BIGTIFFDEFLATEMULTI },
        {IDM_ACQUIREFILE_BIGTIFF_JPEG           ,  DTWAIN_BIGTIFFJPEGMULTI },
        {IDM_ACQUIREFILE_BIGTIFF_LZW            ,  DTWAIN_BIGTIFFLZWMULTI },
        {IDM_ACQUIREFILE_BIGTIFF_PACKBITS       ,  DTWAIN_BIGTIFFPACKBITS },
        {IDM_ACQUIREFILE_BIGTIFF_CCITTRLE       ,  DTWAIN_BIGTIFFCCITTRLEMULTI},
        {IDM_ACQUIREFILE_BIGTIFF_CCITTRLEW      ,  DTWAIN_BIGTIFFCCITTRLEWMULTI},
        {IDM_ACQUIREFILE_BMP                    ,  DTWAIN_BMP },
        {IDM_ACQUIREFILE_BMPRLE                 ,  DTWAIN_BMP_RLE },
        {IDM_ACQUIREFILE_DCX                    ,  DTWAIN_DCX },
        {IDM_ACQUIREFILE_ENHANCEDMETAFILE       ,  DTWAIN_EMF },
        {IDM_ACQUIREFILE_GIF                    ,  DTWAIN_GIF },
        {IDM_ACQUIREFILE_ICO                    ,  DTWAIN_ICO },
        {IDM_ACQUIREFILE_ICOVISTA               ,  DTWAIN_ICO_VISTA },
        {IDM_ACQUIREFILE_JPEG                   ,  DTWAIN_JPEG },
        {IDM_ACQUIREFILE_JPEG2000               ,  DTWAIN_JPEG2000 },
        {IDM_ACQUIREFILE_JPEGXR                 ,  DTWAIN_JPEGXR },
        {IDM_ACQUIREFILE_JPEGXL                 ,  DTWAIN_JPEGXL },
        {IDM_ACQUIREFILE_PAINTSHOP              ,  DTWAIN_PSD },
        {IDM_ACQUIREFILE_PCX                    ,  DTWAIN_PCX },
        {IDM_ACQUIREFILE_PDF                    ,  DTWAIN_PDFMULTI },
        {IDM_ACQUIREFILE_PDF_ASCII85            ,  DTWAIN_PDFMULTI },
        {IDM_ACQUIREFILE_PDF_RC4_40BIT          ,  DTWAIN_PDFMULTI },
        {IDM_ACQUIREFILE_PDF_RC4_128BIT         ,  DTWAIN_PDFMULTI },
        {IDM_ACQUIREFILE_PDF_AES_128BIT         ,  DTWAIN_PDFMULTI },
        {IDM_ACQUIREFILE_PDF_AES_256BIT         ,  DTWAIN_PDFMULTI },
        {IDM_ACQUIREFILE_PNG                    ,  DTWAIN_PNG },
        {IDM_ACQUIREFILE_POSTSCRIPTLEVEL1       ,  DTWAIN_POSTSCRIPT1MULTI },
        {IDM_ACQUIREFILE_POSTSCRIPTLEVEL2       ,  DTWAIN_POSTSCRIPT2MULTI },
        {IDM_ACQUIREFILE_POSTSCRIPTLEVEL3       ,  DTWAIN_POSTSCRIPT3MULTI },
        {IDM_ACQUIREFILE_SVG                    ,  DTWAIN_SVG },
        {IDM_ACQUIREFILE_SVGZ                   ,  DTWAIN_SVGZ },
        {IDM_ACQUIREFILE_TGA                    ,  DTWAIN_TGA },
        {IDM_ACQUIREFILE_TGARLE                 ,  DTWAIN_TGA_RLE },
        {IDM_ACQUIREFILE_TEXT                   ,  DTWAIN_TEXTMULTI },
        {IDM_ACQUIREFILE_TIFF_NOCOMPRESSION     ,  DTWAIN_TIFFNONEMULTI },
        {IDM_ACQUIREFILE_TIFF_GROUP3            ,  DTWAIN_TIFFG3MULTI },
        {IDM_ACQUIREFILE_TIFF_GROUP4            ,  DTWAIN_TIFFG4MULTI },
        {IDM_ACQUIREFILE_TIFF_FLATE             ,  DTWAIN_TIFFDEFLATEMULTI },
        {IDM_ACQUIREFILE_TIFF_JPEG              ,  DTWAIN_TIFFJPEGMULTI },
        {IDM_ACQUIREFILE_TIFF_LZW               ,  DTWAIN_TIFFLZWMULTI },
        {IDM_ACQUIREFILE_TIFF_PACKBITS          ,  DTWAIN_TIFFPACKBITSMULTI },
        {IDM_ACQUIREFILE_WEBP                   ,  DTWAIN_WEBP },
        {IDM_ACQUIREFILE_WINDOWSMETAFILE        ,  DTWAIN_WMF },
        {IDM_ACQUIREFILE_WIRELESSBITMAP         ,  DTWAIN_WBMP_RESIZED },
        {IDM_ACQUIREFILE_TIFF_CCITTRLE          ,  DTWAIN_TIFFCCITTRLEMULTI},
        {IDM_ACQUIREFILE_TIFF_CCITTRLEW         ,  DTWAIN_TIFFCCITTRLEWMULTI},
    };

const UINT nFirstAcquireSourceID = IDM_ACQUIREFILESOURCE_WINDOWSBMP;
const UINT nLastAcquireSourceID = IDM_ACQUIREFILESOURCE_DEJAVU;

const UINT nFirstAcquireFileID = IDM_ACQUIREFILE_BIGTIFF_NOCOMPRESSION;
const UINT nLastAcquireFileID = IDM_ACQUIREFILE_BIGTIFF_CCITTRLEW;
const UINT numDTWAINFileTypes = sizeof(g_allDTWAINFileTypes) / sizeof(g_allDTWAINFileTypes[0]);


UINT g_AllMenuItems[] = { IDM_SELECT_SOURCE,
                          IDM_SELECT_SOURCE_BY_NAME,
                          IDM_SELECT_DEFAULT_SOURCE,
                          IDM_SELECT_SOURCE_CUSTOM,
                          IDM_SOURCE_PROPS,
                          IDM_CLOSE_SOURCE,
                          IDM_EXIT,
                          IDM_ACQUIRE_NATIVE,
                          IDM_ACQUIRE_BUFFERED,
                          IDM_ACQUIRE_FILE_DTWAIN,
                          IDM_ACQUIRE_FILE_SOURCE,
                          IDM_SHOW_PREVIEW,
                          IDM_USE_SOURCE_UI,
                          IDM_DISCARD_BLANKS,
                          IDM_SHOW_BARCODEINFO };

TCHAR g_CustomLanguage[256];
TCHAR g_JPEGXLPath[_MAX_PATH];

DTWAIN_PDFTEXTELEMENT g_PDFTextElement;
int g_BlankThresholdPct = 98;

#include "DebugUtils.h"

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    MSG msg;
    HACCEL hAccelTable;
    if ( !DTWAIN_IsTwainAvailable() )
    {
        MessageBoxA(NULL, TWAINDLLS " was not found!\r\nExiting...", "Error", MB_ICONSTOP);
        return FALSE;
    }


    // Initialize global strings
    LoadString(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadString(hInstance, IDC_DTWDEMO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
        return FALSE;

    g_hInstance = hInstance;
    hAccelTable = LoadAccelerators(hInstance, (LPCTSTR)IDC_DTWDEMO);

    /* Initialize DTWAIN */
    while (1)
    {
        if (DTWAIN_SysInitialize())
            break; 

        /* Failed, so either the user exits the program, or copies the 
           proper text resource files to a folder (on the path or to the 
           ALTERNATE_RESOURCE_PATH) */
        LONG nValue =
            MessageBox(g_hWnd, _T("Initialization failed.  Select OK to reattempt DTWAIN initialization, Cancel to exit..."), _T("Retry Initialization"), MB_OKCANCEL);
        if (nValue == IDOK)
            continue;
        else
            return 0;
    }

    ReloadCustomStrings();

    g_JPEGXLPath[0] = 0;

    DTWAIN_SetAppInfoA("1.0","Demo Program Menu", "Demo Program Family", "Demo Program Name");

    /* Allow DTWAIN messages to be sent directly to our Window proc */
    DTWAIN_StartTwainSession(g_hWnd, NULL);

    DTWAIN_EnableMsgNotify(TRUE);

    /* Enable the OCR interface */
    DTWAIN_InitOCRInterface();

    /* Also allow DTWAIN messages to be sent to our callback */
    DTWAIN_SetCallback(TwainCallbackProc,0);

    /* Call function to determine the DTWAIN version */
    DTWAIN_GetVersion(&nMajorVer, &nMinorVer, &nDTwainType);

    /* Create a PDF text element for usage when acquiring to a PDF file */
    g_PDFTextElement = DTWAIN_CreatePDFTextElement();

    /* Position, font height, font color, and display pages for the PDF text element */
    DTWAIN_SetPDFTextElementFloat(g_PDFTextElement, 25, 0, DTWAIN_PDFTEXTELEMENT_FONTHEIGHT);
    DTWAIN_SetPDFTextElementLong(g_PDFTextElement, 100, 100, DTWAIN_PDFTEXTELEMENT_POSITION);
    DTWAIN_SetPDFTextElementLong(g_PDFTextElement, DTWAIN_MakeRGB(127, 127, 127), 0, DTWAIN_PDFTEXTELEMENT_COLOR);
    DTWAIN_SetPDFTextElementLong(g_PDFTextElement, DTWAIN_PDFTEXT_ALLPAGES, 0, DTWAIN_PDFTEXTELEMENT_DISPLAYFLAGS);

    /* Main message loop: */
    while (GetMessage(&msg, NULL, 0, 0))
    {
        if ( !DTWAIN_IsTwainMsg(&msg) )  // send message to TWAIN if DTWAIN message
        {
            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
    }
    DTWAIN_SysDestroy();

    return (int)msg.wParam;
}


ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEX wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = (WNDPROC)WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, (LPCTSTR)IDI_DTWDEMO);
    wcex.hCursor        = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = (LPCTSTR)IDC_DTWDEMO;
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = (HICON)LoadIcon((HINSTANCE)wcex.hInstance, (LPCTSTR)IDI_SMALL);

    return RegisterClassEx(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   g_hWnd = CreateWindow(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hInstance, NULL);
   EnableFileXFerMenuItems(NULL, FALSE);
   if (!g_hWnd)
   {
      return FALSE;
   }

   ShowWindow(g_hWnd, nCmdShow);
   UpdateWindow(g_hWnd);

   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    UINT wmId, wmEvent;
    TCHAR szHello[MAX_LOADSTRING];
    LoadString(hInst, IDS_HELLO, szHello, MAX_LOADSTRING);

    switch (message)
    {
        case WM_CREATE:
            g_Menu = GetMenu(hWnd);
            EnableSourceItems(FALSE);
            EnableFileXFerMenuItems(NULL, FALSE);
            CheckMenuItem(g_Menu, IDM_USE_SOURCE_UI, MF_BYCOMMAND | MF_CHECKED);
            CheckMenuItem(g_Menu, IDM_SHOW_PREVIEW, MF_BYCOMMAND | MF_CHECKED);
            CheckMenuItem(g_Menu, IDM_SHOW_BARCODEINFO, MF_BYCOMMAND | MF_CHECKED);
            break;

        case WM_COMMAND:
            wmId    = LOWORD(wParam);
            wmEvent = HIWORD(wParam);

            UINT i;
            if (wmId >= nFirstAcquireSourceID && wmId <= nLastAcquireFileID)
            {
                for (i = 0; i < numDTWAINFileTypes; ++i)
                {
                    if (g_allDTWAINFileTypes[i].resourceId == wmId)
                    {
                        EnableAllMenuItems(FALSE);
                        g_FileType = g_allDTWAINFileTypes[i].dtwainType;

                        /* If JPEG-XL, make sure that the JPEG-XL components are installed */
                        if ( g_FileType == DTWAIN_JPEGXL )
                        {
                            if ( !DTWAIN_IsFileTypeSupported(DTWAIN_JPEGXL) )
                            {
                                // Display a dialog explaining that the JPEG XL
                                // components are unavailable.
                                PromptUserToCorrectJxlInstallation(DTWAIN_GetLastError());
                                EnableAllMenuItems(TRUE);
                                return 0;
                            }
                        }
                        else
                        /* Check if TEXT type is acquired */
                        if ( g_FileType == DTWAIN_TEXTMULTI )
                        {
                            /* Initialize the OCR engine if it's available */
                            if (!DTWAIN_IsFileTypeSupported(DTWAIN_TEXTMULTI) )
                            {
                                wchar_t szErr[1024], szErr2[100];
                                DTWAIN_GetErrorStringW(DTWAIN_ERR_OCR_NOTACTIVE, szErr, 1024);
                                MessageBoxW(g_hWnd, szErr, errorText, MB_ICONSTOP);
                                EnableAllMenuItems(TRUE);
                                return 0;
                            }
                        }

                        AcquireFile(g_allDTWAINFileTypes[i].resourceId < nFirstAcquireFileID, 
                                              g_allDTWAINFileTypes[i].resourceId, 
                                              g_allDTWAINFileTypes[i].dtwainType);
                        EnableAllMenuItems(TRUE);
                        break;
                    }
                }
                return 0;
            }

            /* Parse the menu selections : */
            switch (wmId)
            {
                case IDM_ABOUT:
                   DialogBox(hInst, (LPCTSTR)IDD_ABOUTBOX, hWnd, (DLGPROC)About);
                   break;

                case IDM_HELP_OPTIONS:
                    DisplayOptions();
                    break;

                case IDM_SELECT_SOURCE:
                case IDM_SELECT_SOURCE_BY_NAME:
                case IDM_SELECT_DEFAULT_SOURCE:
                case IDM_SELECT_SOURCE_CUSTOM:
                    SelectTheSource(wmId);
                break;

                case IDM_SOURCE_PROPS:
                    DisplaySourceProps();
                break;

                case IDM_CLOSE_SOURCE:
                    if ( g_CurrentSource )
                    {
                        DTWAIN_CloseSource(g_CurrentSource);
                        g_CurrentSource = NULL;
                        EnableSourceItems(FALSE);
                        EnableFileXFerMenuItems(NULL, FALSE);
                        SetCaptionToSourceName();
                    }
                break;

                case IDM_ACQUIRE_NATIVE:
                    EnableAllMenuItems(FALSE);
                    AcquireNative();
                    EnableAllMenuItems(TRUE);
                break;

                case IDM_ACQUIRE_BUFFERED:
                    EnableAllMenuItems(FALSE);
                    AcquireBuffered();
                    EnableAllMenuItems(TRUE);
                break;

                case IDM_ACQUIRETEST_USEGETMESSAGE:
                    ToggleCheckedItem(IDM_ACQUIRETEST_USEGETMESSAGE);
                    if (g_CurrentSource)
                    {
                        BOOL useGetMessage = GetToggleMenuState(IDM_ACQUIRETEST_USEGETMESSAGE);
                        DTWAIN_EnablePeekMessageLoop(g_CurrentSource, !useGetMessage);
                    }
                break;

                case IDM_USE_SOURCE_UI:
                    ToggleCheckedItem(IDM_USE_SOURCE_UI);
                break;

                case IDM_DISCARD_BLANKS:
                    ToggleCheckedItem(IDM_DISCARD_BLANKS);
                    if (GetToggleMenuState(IDM_DISCARD_BLANKS))
                    {
                        DisplayBlankThresholdOptions();
                    }
                break;

                case IDM_SHOW_PREVIEW:
                    ToggleCheckedItem(IDM_SHOW_PREVIEW);
                break;

                case IDM_SHOW_BARCODEINFO:
                    ToggleCheckedItem(IDM_SHOW_BARCODEINFO);
                break;

                case IDM_LOGGING_OPTIONS:
                    DisplayLoggingOptions();
                break;

                case ID_LANGUAGE_ENGLISH            : 
                case ID_LANGUAGE_FRENCH             : 
                case ID_LANGUAGE_SPANISH            : 
                case ID_LANGUAGE_ITALIAN            : 
                case ID_LANGUAGE_GERMAN             : 
                case ID_LANGUAGE_DUTCH              : 
                case ID_LANGUAGE_GREEK              :
                case ID_LANGUAGE_JAPANESE           :
                case ID_LANGUAGE_KOREAN             :
                case ID_LANGUAGE_TRADITIONALCHINESE :
                case ID_LANGUAGE_RUSSIAN            : 
                case ID_LANGUAGE_ROMANIAN           : 
                case ID_LANGUAGE_SIMPLIFIEDCHINESE  : 
                case ID_LANGUAGE_PORTUGUESE:
                case ID_LANGUAGE_TURKISH:
                case ID_LANGUAGE_CANTONESE:
                    LoadLanguage(wmId);
                break;

                case ID_LANGUAGE_CUSTOMLANGUAGE:
                    DisplayCustomLangDlg();
                break;

                case IDM_EXIT:
                    if (!DTWAIN_IsAcquiring())
                        DestroyWindow(hWnd);
                    else
                        MessageBoxW(NULL, sourceAcquiringErrorText, errorText, MB_OK);
                    return 0;
                default:
                   return DefWindowProc(hWnd, message, wParam, lParam);
            }
            break;
        case WM_CLOSE:
            if (!DTWAIN_IsAcquiring())
                DestroyWindow(hWnd);
            else
                MessageBoxW(NULL, sourceAcquiringErrorText, infoText, MB_OK);
            return 0;
        break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
   }
   return 0;
}

void LoadLanguage(int message)
{
    LPCSTR langugeToLoad = NULL;
    int numLanguages = sizeof(g_allLanguages) / sizeof(g_allLanguages[0]);
    for (int i = 0; i < numLanguages; ++i)
    {
        if (message == g_allLanguages[i].langID)
        {
            LoadLanguageStrings(g_allLanguages[i].language);
            return;
        }
    }
}

void LoadLanguageStrings(LPCTSTR szLang)
{
    const char* szPath[] = { "",  ALTERNATE_RESOURCE_PATH };

    int i;
    for (i = 0; i < 2; ++i)
    {
        DTWAIN_SetResourcePathA(szPath[i]);
        BOOL bRet = DTWAIN_LoadCustomStringResources(szLang);
        if (bRet)
        {
            wchar_t szText1[100], szText2[100];
            DTWAIN_GetResourceStringW(DTWAIN_RESOURCE_LANGRESOURCELOADED_TEXT, szText1, 100);
            DTWAIN_GetResourceStringW(DTWAIN_RESOURCE_SUCCESS_TEXT, szText2, 100);
            MessageBoxW(g_hWnd, szText1, szText2, MB_OK);
            ReloadCustomStrings();
            break;
        }
        else
        if (i == 1)
        {
            wchar_t szLastError[1024];
            DTWAIN_GetErrorStringW(DTWAIN_GetLastError(), szLastError, 1024);
            MessageBoxW(NULL, szLastError, errorText, MB_ICONSTOP);
            break;
        }
    }
}

void ToggleCheckedItem(UINT resId)
{
    UINT nState = GetMenuState(g_Menu, resId, MF_BYCOMMAND);
    if ( nState != -1 )
    {
        UINT flag = (nState & MF_CHECKED)?MF_UNCHECKED : MF_CHECKED;
        CheckMenuItem(g_Menu, resId, flag);
    }
}

BOOL GetToggleMenuState(UINT resID)
{
    UINT nState = GetMenuState(g_Menu, resID, MF_BYCOMMAND);
    if ( nState != -1 )
        return (nState & MF_CHECKED)?TRUE:FALSE;
    return TRUE;
}

BOOL IsMenuItemEnabled(UINT resID) 
{
    UINT nState = GetMenuState(g_Menu, resID, MF_BYCOMMAND);
    if (nState != -1)
        return (nState & (MF_DISABLED | MF_GRAYED)) ? FALSE: TRUE;
    return FALSE;
}

void SelectTheSource(int nWhich)
{
    DTWAIN_SOURCE tempSource=NULL;
    LONG customSelectionRetCode = 0;
    if ( g_CurrentSource )
    {
        int nReturn = MessageBoxW(g_hWnd, L"For this demo, only one Source can be opened.\r\n"
                                          L"Close current Source?", infoText, MB_YESNO);
        if (nReturn == IDYES)
        {
            DTWAIN_CloseSource(g_CurrentSource);
            g_CurrentSource = NULL;
            SetCaptionToSourceName();
            EnableSourceItems(FALSE);
        }
        else
            return;
    }

    EnableSelectSourceItems(FALSE);
    switch (nWhich)
    {
        case IDM_SELECT_SOURCE:
            tempSource = DTWAIN_SelectSource2(NULL, NULL,0,0, 
                DTWAIN_DLG_CENTER_CURRENT_MONITOR | DTWAIN_DLG_SORTNAMES 
                | DTWAIN_DLG_TOPMOSTWINDOW | DTWAIN_DLG_HIGHLIGHTFIRST);
        break;

        case IDM_SELECT_DEFAULT_SOURCE:
            tempSource = DTWAIN_SelectDefaultSource();
        break;

        case IDM_SELECT_SOURCE_BY_NAME:
            tempSource = DisplayGetNameDlg(&customSelectionRetCode);
        break;

        case IDM_SELECT_SOURCE_CUSTOM:
            tempSource = DisplayCustomDlg(&customSelectionRetCode);
        break;
    }
    EnableSelectSourceItems(TRUE);
    if ( tempSource )
    {
        if ( DTWAIN_OpenSource(tempSource) )
        {
            // Enable the barcode detection (only valid if source supports barcode detection)
            DTWAIN_EnableBarcodeDetection(tempSource, TRUE);

            // We want to make sure that when we acquire to a PDF file, we will "stamp"
            // each PDF page with the text that g_PDFTextElement will have (see TwainCallbackProc)
            DTWAIN_AddPDFTextElement(tempSource, g_PDFTextElement);

            // Enable all of the items in the menu, depending on what the source supports
            EnableBarcodeMenuItem(tempSource);
            EnableFileXFerMenuItems(tempSource, TRUE);
            EnableSourceItems(TRUE);

            g_CurrentSource = tempSource;
            SetCaptionToSourceName();
            DTWAIN_EnableFeeder(tempSource, TRUE);

            // Enable or disable the PeekMessage() TWAIN loop processing
            DTWAIN_EnablePeekMessageLoop(tempSource, !GetToggleMenuState(IDM_ACQUIRETEST_USEGETMESSAGE));
        }
        else
        {
            LONG lastError = DTWAIN_GetLastError();
            wchar_t sMsg[1024];
            DTWAIN_GetErrorStringW(lastError, sMsg, 1024);
            MessageBoxW(g_hWnd, sMsg,infoText, MB_ICONSTOP);
        }
    }
    else
    {
        EnableFileXFerMenuItems(NULL, FALSE);
        DisableFileXFerSubItems();

        LONG lastError = DTWAIN_GetLastError();
        if ( lastError == DTWAIN_ERR_SOURCESELECTION_CANCELED || customSelectionRetCode == IDCANCEL)
        {
            lastError = DTWAIN_ERR_SOURCESELECTION_CANCELED;
            wchar_t sMsg[1024];
            DTWAIN_GetErrorStringW(lastError, sMsg, 1024);
            MessageBoxW(g_hWnd, sMsg,infoText, MB_ICONINFORMATION);
        }
        else
        {
            wchar_t szCancelMsg[256];

            // We will use the wide version, to ensure we get the proper UTF-8 string
            DTWAIN_GetErrorStringW(lastError, szCancelMsg, 256);
            MessageBoxW(g_hWnd, szCancelMsg, infoText, MB_ICONSTOP);
        }
    }
}

void SetCaptionToSourceName()
{
    TCHAR szBuf[256];
    TCHAR szTotal[320];

    lstrcpy(szBuf, szTitle);

    if ( g_CurrentSource )
    {
        DTWAIN_GetSourceProductName(g_CurrentSource, szBuf, 255);
        wsprintf(szTotal, _T("%s - %s"), szTitle, szBuf);
        SetWindowText(g_hWnd, szTotal);
    }
    else
        SetWindowText(g_hWnd, szTitle);
}

void SetUpAcquire()
{
    /* Check if feeder or duplex is supported */
    if (DTWAIN_IsFeederSupported(g_CurrentSource) || DTWAIN_IsDuplexSupported(g_CurrentSource))
        DialogBox(g_hInstance, (LPCTSTR)IDD_dlgSettings, g_hWnd, (DLGPROC)DisplayAcquireSettingsProc);

    /* Check if we want to discard blank pages */
    DTWAIN_SetBlankPageDetection(g_CurrentSource, (double)g_BlankThresholdPct, DTWAIN_BP_AUTODISCARD_ANY,
                                 GetToggleMenuState(IDM_DISCARD_BLANKS));

    BOOL bRet = FALSE;
    EnableSourceItems(FALSE);
}

void GenericAcquire(LONG nWhichOne)
{
    SetUpAcquire();

    LONG ErrStatus;
    BOOL bRet = FALSE;
    EnableSourceItems(FALSE);
    g_AcquireArray = DTWAIN_CreateAcquisitionArray();
    if (nWhichOne == 0)
    {
        bRet = DTWAIN_AcquireNativeEx(
                                g_CurrentSource,
                                DTWAIN_PT_DEFAULT, /* Use default */
                                DTWAIN_ACQUIREALL, /* Get all pages */
                                GetToggleMenuState(IDM_USE_SOURCE_UI),
                                FALSE,  /* Close Source when UI is closed */
                                g_AcquireArray,
                                &ErrStatus /* Error Status */
                            );
    }
    else
    {
        bRet = DTWAIN_AcquireBufferedEx(
                                g_CurrentSource,
                                DTWAIN_PT_DEFAULT, /* Use default */
                                DTWAIN_ACQUIREALL, /* Get all pages */
                                GetToggleMenuState(IDM_USE_SOURCE_UI),
                                TRUE,  /* Close Source when UI is closed */
                                g_AcquireArray,
                                &ErrStatus /* Error Status */
                            );
    }

    if (!bRet)
    {
        LONG lastError = DTWAIN_GetLastError();
        wchar_t szError[1024];
        if (ErrStatus == DTWAIN_TN_ACQUIRECANCELED)
        {
            wchar_t szErrorW[1024];
            DTWAIN_GetResourceStringW(DTWAIN_ERR_ACQUISITION_CANCELED, szErrorW, 1023);
            MessageBoxW(NULL, szErrorW, infoText, MB_ICONSTOP);
        }
        else
        {
            DTWAIN_GetErrorStringW(lastError, szError, 1023);
            MessageBoxW(NULL, szError, errorText, MB_ICONSTOP);
        }
        DTWAIN_DestroyAcquisitionArray(g_AcquireArray, FALSE);
        EnableSourceItems(TRUE);
        return;
    }

    WaitLoop();
    if ( DTWAIN_ArrayGetCount(g_AcquireArray) == 0 )
    {
        wchar_t pageCountText[200];
        wsprintfW(pageCountText, L"No ");
        wcscat(pageCountText, imagesAcquiredText);
        MessageBoxW(g_hWnd, pageCountText, L"", MB_ICONSTOP);
        DTWAIN_DestroyAcquisitionArray(g_AcquireArray, FALSE);
        EnableSourceItems(TRUE);
        return;
    }
    RetrieveAndDisplayDibs(g_hInstance, g_AcquireArray, IDD_dlgDib, g_hWnd);
    DTWAIN_DestroyAcquisitionArray( g_AcquireArray, TRUE );
    EnableSourceItems(TRUE);
}

void AcquireNative()
{
    GenericAcquire(0);
}

void AcquireBuffered()
{
    GenericAcquire(1);
}

void AcquireFile(BOOL bUseSource, LONG resourceID, LONG fileType)
{
    LONG ErrStatus;
    LONG FileFlags = DTWAIN_USELONGNAME;
    BOOL bAcquireOK = TRUE;
    DTWAIN_ARRAY AFileNames = 0;
    BOOL UseUI;
    wchar_t szError[256];
    INT_PTR retValue;

    if (bUseSource)
    {
        MessageBoxW(g_hWnd, L"Note: Image preview is not available when acquiring files using Source Mode", infoText, MB_ICONSTOP);
        FileFlags |= DTWAIN_USESOURCEMODE;
    }
    else
        FileFlags |= DTWAIN_USENATIVE;

    if (IsAcquirePDF(resourceID))
    {
        memset(&AllPDFInfo, 0, sizeof(PDFInfo));
        DisplayPDFOptionsDlg(resourceID != IDM_ACQUIREFILE_PDF && resourceID != IDM_ACQUIREFILE_PDF_ASCII85);
        DTWAIN_SetPDFAuthorA(g_CurrentSource, AllPDFInfo.szPDFAuthor);
        DTWAIN_SetPDFCreatorA(g_CurrentSource, AllPDFInfo.szPDFCreator);
        DTWAIN_SetPDFTitleA(g_CurrentSource, AllPDFInfo.szPDFTitle);
        DTWAIN_SetPDFKeywordsA(g_CurrentSource, AllPDFInfo.szPDFKeywords);
        DTWAIN_SetPDFSubjectA(g_CurrentSource, AllPDFInfo.szPDFSubject);
    }

    if (IsAcquirePDFEncrypted(resourceID))
    {
        /* Set all encryption / encoding options to "off" */
        DTWAIN_SetPDFEncryptionA(g_CurrentSource, FALSE, NULL, NULL, 0, 0);
        DTWAIN_SetPDFAESEncryption(g_CurrentSource, DTWAIN_PDF_AES128, FALSE);
        DTWAIN_SetPDFAESEncryption(g_CurrentSource, DTWAIN_PDF_AES256, FALSE);
        DTWAIN_SetPDFASCIICompression(g_CurrentSource, FALSE);

        BOOL bUseStrong = FALSE;
        switch (resourceID)
        {
            case IDM_ACQUIREFILE_PDF_RC4_128BIT:
            case IDM_ACQUIREFILE_PDF_AES_256BIT:
            case IDM_ACQUIREFILE_PDF_AES_128BIT:
                bUseStrong = TRUE;
        }
        DTWAIN_SetPDFEncryptionA(g_CurrentSource, TRUE, AllPDFInfo.szPDFUserPass, AllPDFInfo.szPDFOwnerPass, 
                                 DTWAIN_PDF_ALLOWALL, bUseStrong);
        if (resourceID == IDM_ACQUIREFILE_PDF_AES_128BIT)
            DTWAIN_SetPDFAESEncryption(g_CurrentSource, DTWAIN_PDF_AES128, TRUE);
        else
        if (resourceID == IDM_ACQUIREFILE_PDF_AES_256BIT)
            DTWAIN_SetPDFAESEncryption(g_CurrentSource, DTWAIN_PDF_AES256, TRUE);
    }

    else
    if (resourceID == IDM_ACQUIREFILE_PDF_ASCII85)
    {
        DTWAIN_SetPDFASCIICompression(g_CurrentSource, TRUE);
    }
    retValue = DisplayGetFileNameDlg();
    if (g_FileName[0] == 0 && retValue != IDCANCEL)
    {
        MessageBoxW(g_hWnd, blankNameText, errorText, MB_ICONSTOP);
        return;
    }
    if (retValue == IDCANCEL)
        return;
    /* This is just one of many options that can be set
        for DTWAIN / PDF support */

    if ( fileType == DTWAIN_PDFMULTI )
        DTWAIN_SetPDFPageSize(g_CurrentSource, DTWAIN_FS_USLETTER, 0, 0);

    /* Check if TEXT type is acquired */
    if ( fileType == DTWAIN_TEXTMULTI )
    {
        if ( !DTWAIN_SelectDefaultOCREngine() )
        {
            wchar_t lastErrorText[1024];
            wchar_t errorText[100];
            DTWAIN_GetErrorStringW(DTWAIN_GetLastError(), lastErrorText, 1024);
            MessageBoxW(g_hWnd, lastErrorText, errorText, MB_ICONSTOP);
            return;
        }
    }

    SetUpAcquire();

    /* Acquire the file */
    UseUI = GetToggleMenuState(IDM_USE_SOURCE_UI);
    EnableSourceItems(FALSE);
    bAcquireOK = DTWAIN_AcquireFile(g_CurrentSource, 
                                    g_FileName,
                                    fileType,
                                    FileFlags | DTWAIN_CREATE_DIRECTORY,
                                    DTWAIN_PT_DEFAULT, /* Use default */
                                    DTWAIN_ACQUIREALL, /* Get all pages */
                                    UseUI,
                                    TRUE,  /* Close Source when UI is closed */
                                    &ErrStatus /* Error Status */
                                  );
    if (!bAcquireOK)
    {
        DTWAIN_GetErrorStringW(DTWAIN_GetLastError(), szError, 255);
    }
    WaitLoop();
    EnableWindow(g_hWnd, TRUE);
    EnableSourceItems(TRUE);
    wchar_t pageCountText[256];
    LONG pageCount = DTWAIN_GetFileSavePageCount(g_CurrentSource);
    wsprintfW(pageCountText, L"%d ", pageCount);
    wcscat(pageCountText, imagesAcquiredText);
    if ( !bAcquireOK  || !bPageOK )
    {
        if ( !bAcquireOK)
            MessageBoxW(g_hWnd, szError, errorText, MB_ICONSTOP);
        else
            MessageBoxW(g_hWnd, pageCountText, L"", MB_OK);
        return;
    }
    else
    {
        MessageBoxW(g_hWnd, pageCountText, L"", MB_OK);
    }
}


DTWAIN_SOURCE DisplayGetNameDlg(LONG *result)
{
    g_NamedSource = NULL;
    *result = DialogBox(g_hInstance, (LPCTSTR)IDD_dlgEnterSourceName, g_hWnd, (DLGPROC)EnterSourceNameProc);
    return g_NamedSource;
}

INT_PTR DisplayGetFileNameDlg()
{
    return DialogBox(g_hInstance, (LPCTSTR)IDD_dlgEnterFileName, g_hWnd, (DLGPROC)EnterFileNameProc);
}

INT_PTR DisplayPDFOptionsDlg(BOOL bIsEncrypted)
{
    AllPDFInfo.bUseEncryption = bIsEncrypted;
    return DialogBox(g_hInstance, (LPCTSTR)IDD_dlgPDFOptions, g_hWnd, (DLGPROC)PDFSettingsProc);
}

void DisplayCustomLangDlg()
{
    DialogBox(g_hInstance, (LPCTSTR)IDD_dlgEnterCustomLangName, g_hWnd, (DLGPROC)EnterCustomLangNameProc);
}

void DisplayBarCodeInfo()
{
    DialogBox(g_hInstance, (LPCTSTR)IDD_dlgBarCodes, g_hWnd, (DLGPROC)DisplayBarCodeInfoProc);
}

DTWAIN_SOURCE DisplayCustomDlg(LONG* result)
{
    g_NamedSource = NULL;
    *result = DialogBox(g_hInstance, (LPCTSTR)IDD_dlgSelectCustom, g_hWnd, (DLGPROC)DisplayCustomSelectProc);
    return g_NamedSource;
}

void DisplayOptions()
{
    if ( DialogBox(g_hInstance, (LPCTSTR)IDD_dlgOptions, g_hWnd, (DLGPROC)DisplayOptionsProc) == IDOK)
    {
        DTWAIN_SetComponentPath(DTWAIN_COMPONENT_JPEGXL, g_JPEGXLPath);
    }
}

void DisplaySourceProps()
{
    DialogBox(g_hInstance, (LPCTSTR)IDD_dlgProperties, g_hWnd, (DLGPROC)DisplaySourcePropsProc);
}


void DisplayBlankThresholdOptions()
{
    DialogBox(g_hInstance, (LPCTSTR)IDD_dlgEnterBlankThreshold, g_hWnd, (DLGPROC)DisplayBlankThresholdProc);
}

void DisplayLoggingOptions()
{
    LONG LogFlags = DTWAIN_LOG_ALL &~ (DTWAIN_LOG_ISTWAINMSG | DTWAIN_LOG_DECODE_TWEVENT | DTWAIN_LOG_USEFILE | DTWAIN_LOG_DEBUGMONITOR | DTWAIN_LOG_CONSOLE);
    if ( DialogBox(g_hInstance, (LPCTSTR)IDD_dlgDebug, g_hWnd, (DLGPROC)DisplayLoggingProc) == IDOK )
    {
        // Make sure we make this exclusive by turning off all logging
        DTWAIN_SetTwainLog(0, _T(""));
        switch (g_LogType)
        {
            case 0:
            break;

            case 1:
                DTWAIN_SetTwainLog(DTWAIN_LOG_USEFILE | LogFlags, g_LogFileName);
            break;

            case 2:
                DTWAIN_SetTwainLog(DTWAIN_LOG_DEBUGMONITOR | LogFlags, _T(""));
            break;

            case 3:
                DTWAIN_SetTwainLog(DTWAIN_LOG_CONSOLE | LogFlags, _T(""));
            break;
        }
    }
}

void EnableSourceItems(BOOL bEnable)
{
    UINT nOptions;
    if ( !bEnable )
        nOptions = MF_BYCOMMAND | MF_GRAYED;
    else
        nOptions = MF_BYCOMMAND | MF_ENABLED;

    EnableMenuItem(g_Menu,IDM_SOURCE_PROPS, nOptions);
    EnableMenuItem(g_Menu,IDM_CLOSE_SOURCE, nOptions);
    EnableMenuItem(g_Menu,IDM_ACQUIRE_NATIVE, nOptions);
    EnableMenuItem(g_Menu,IDM_ACQUIRE_BUFFERED, nOptions);
    EnableMenuItem(g_Menu,IDM_ACQUIRE_FILE_DTWAIN, nOptions);
    EnableMenuItem(g_Menu,IDM_ACQUIRE_FILE_SOURCE, nOptions);
    EnableMenuItem(g_Menu,IDM_ACQUIRE_CLIPBOARD, nOptions);
    EnableMenuItem(g_Menu,IDM_ACQUIRE_OPTIONS, nOptions);
}

void EnableSelectSourceItems(BOOL bEnable)
{
    UINT nOptions;
    if (!bEnable)
        nOptions = MF_BYCOMMAND | MF_GRAYED;
    else
        nOptions = MF_BYCOMMAND | MF_ENABLED;
    EnableMenuItem(g_Menu, IDM_SELECT_SOURCE, nOptions);
    EnableMenuItem(g_Menu, IDM_SELECT_SOURCE_BY_NAME, nOptions);
    EnableMenuItem(g_Menu, IDM_SELECT_SOURCE_CUSTOM, nOptions);
    EnableMenuItem(g_Menu, IDM_SELECT_DEFAULT_SOURCE, nOptions);
    EnableMenuItem(g_Menu, IDM_EXIT, nOptions);
}

/* Dialog box to enter custom language name */
LRESULT CALLBACK EnterCustomLangNameProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            return TRUE;
        }

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch( nControl )
            {
                /* Quit the dialog */
                case IDOK:
                {
                    HWND hWndEdit = GetDlgItem(hDlg, IDC_edLangName);
                    GetWindowText(hWndEdit, g_CustomLanguage, 255);
                    LoadLanguageStrings(g_CustomLanguage);
                    EndDialog(hDlg, LOWORD(wParam));
                }
                break;

                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                break;
            }
        }
        break;
    }
    return FALSE;
}


/* Dialog box to display source name to open */
LRESULT CALLBACK EnterSourceNameProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            return TRUE;
        }

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch( nControl )
            {
                /* Quit the dialog */
                case IDOK:
                {
                    TCHAR szBuf[256];
                    DTWAIN_SOURCE tempSource;
                    HWND hWndEdit = GetDlgItem(hDlg, IDC_edSourceName);
                    GetWindowText(hWndEdit, szBuf, 255);
                    tempSource = DTWAIN_SelectSourceByName(szBuf);
                    if ( tempSource )
                    {
                        g_NamedSource = tempSource;
                        EndDialog(hDlg, LOWORD(wParam));
                    }
                    else
                    {
                        wchar_t lastErrorText[1024];
                        DTWAIN_GetErrorStringW(DTWAIN_GetLastError(), lastErrorText, 1024);
                        MessageBoxW(g_hWnd, lastErrorText, errorText, MB_ICONSTOP);
                    }
                }
                break;

                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                break;
            }
        }
        break;
    }
    return FALSE;
}

/* Dialog box to display source name to open */
LRESULT CALLBACK EnterFileNameProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            return TRUE;
        }

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch( nControl )
            {
                /* Quit the dialog */
                case IDOK:
                {
                    HWND hWndEdit = GetDlgItem(hDlg, IDC_edSaveFileName);
                    GetWindowText(hWndEdit, g_FileName, 255);
                    EndDialog(hDlg, LOWORD(wParam));
                }
                break;

                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                break;
            }
        }
        break;
    }
    return FALSE;
}


LRESULT CALLBACK DisplayBlankThresholdProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            char szBuf[10];
            HWND hWndPct = GetDlgItem(hDlg, IDC_edBlankThresholdPct);
            sprintf(szBuf, "%d", g_BlankThresholdPct);
            SetWindowTextA(hWndPct, szBuf);
            return TRUE;
        }

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);
            HWND hWndPct = GetDlgItem(hDlg, IDC_edBlankThresholdPct);
            switch( nControl )
            {
                case IDOK:
                {
                    char szBuf[10];
                    int nThreshold = 0;
                    GetWindowTextA(hWndPct, szBuf, 10);
                    nThreshold = atoi(szBuf);
                    if (nThreshold > 100)
                        nThreshold = 100;
                    g_BlankThresholdPct = nThreshold;
                    EndDialog(hDlg, LOWORD(wParam));
                }
                break;
                
                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                    break;
            }
        }
        break;

    }
    return FALSE;
}

/* Dialog box to display PDF options */
LRESULT CALLBACK PDFSettingsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    static const int ids[] = { IDC_edPDFTitle, IDC_edPDFSubject, IDC_edPDFAuthor,
                               IDC_edPDFCreator, IDC_edPDFKeywords, IDC_edPDFProducer,
                               IDC_edUserPassword, IDC_edOwnerPassword};
    static const int idsEncrypt[] = { IDC_edUserPassword, IDC_edOwnerPassword, IDC_txtUserPassword, IDC_txtOwnerPassword };

    const int producerField = 5;
    const int userpassField = 6;
    const int ownerpassField = 7;
    static const int numIDs = sizeof(ids) / sizeof(ids[0]);
    static HWND allWindowItems[sizeof(ids) / sizeof(ids[0])];
    static char* pPDFInfo[] = { AllPDFInfo.szPDFTitle, AllPDFInfo.szPDFSubject,
                                AllPDFInfo.szPDFAuthor, AllPDFInfo.szPDFCreator, 
                                AllPDFInfo.szPDFKeywords, AllPDFInfo.szPDFProducer,
                                AllPDFInfo.szPDFUserPass, AllPDFInfo.szPDFOwnerPass};
    switch (message)
    {
        case WM_INITDIALOG:
        {
            int i = 0;
            char szProducer[256];
            for (i = 0; i < numIDs; ++i)
            {
                allWindowItems[i] = GetDlgItem(hDlg, ids[i]);
                SetWindowTextA(allWindowItems[i], "(None)");
            }
            DTWAIN_GetResourceStringA(DTWAIN_RESOURCE_COPYRIGHT, szProducer, 255);
            SetWindowTextA(allWindowItems[producerField], szProducer);
            SetWindowTextA(allWindowItems[userpassField], "");
            SetWindowTextA(allWindowItems[ownerpassField], "");
            if (!AllPDFInfo.bUseEncryption)
            {
                const int nItems = sizeof(idsEncrypt) / sizeof(idsEncrypt[0]);
                int i = 0;
                for (int i = 0; i < nItems; ++i)
                    EnableWindow(GetDlgItem(hDlg, idsEncrypt[i]), FALSE);
            }
            return TRUE;
        }
        break;

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch (nControl)
            {
                /* Quit the dialog */
                case IDOK:
                {
                    int i;
                    HWND hStamp = GetDlgItem(hDlg, IDC_chkStampPageNumbers);
                    g_StampPages = SendMessage(hStamp, BM_GETCHECK, 0, 0);
                    for (i = 0; i < numIDs; ++i)
                        GetWindowTextA(allWindowItems[i], pPDFInfo[i], 255);
                    EndDialog(hDlg, LOWORD(wParam));
                }
                break;

                case IDCANCEL:
                {
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                }
                break;
            }
            break;
        }
    }
    return FALSE;
}

LRESULT CALLBACK DisplayLoggingProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            HWND hWndRadio = GetDlgItem(hDlg, IDC_radNoLogging);
            SendMessage(hWndRadio, BM_SETCHECK, BST_CHECKED, 0);
            return TRUE;
        }

        case WM_COMMAND:
        {

            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);
            switch( nControl )
            {
                /* Quit the dialog */
                case IDOK:
                {
                    /* See which radio was selected */
                    HWND hWndRadio = GetDlgItem(hDlg, IDC_radNoLogging);
                    HWND hWndRadio2 = GetDlgItem(hDlg, IDC_radLogToFile);
                    HWND hWndRadio3 = GetDlgItem(hDlg, IDC_radToMonitor);
                    HWND hWndRadio4 = GetDlgItem(hDlg, IDC_radToConsole);

                    if ( SendMessage(hWndRadio, BM_GETCHECK, 0, 0) == BST_CHECKED)
                        g_LogType = 0;
                    else
                    if ( SendMessage(hWndRadio2, BM_GETCHECK, 0,0) == BST_CHECKED)
                    {
                        g_LogType = 1;
                        SendMessage(GetDlgItem(hDlg, IDC_edLogFileName), WM_GETTEXT, MAX_PATH, (LPARAM)g_LogFileName);
                        EndDialog(hDlg, LOWORD(wParam));
                    }
                    else
                    if ( SendMessage(hWndRadio3, BM_GETCHECK, 0,0 == BST_CHECKED) )
                        g_LogType = 2;
                    else
                    if (SendMessage(hWndRadio4, BM_GETCHECK, 0, 0 == BST_CHECKED))
                        g_LogType = 3;
                    EndDialog(hDlg, LOWORD(wParam));
                }
                break;
                
                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                    break;
            }
        }
        break;
    }
    return FALSE;
}

LRESULT CALLBACK DisplayBarCodeInfoProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            memset(szBarCodeText, 0, sizeof(szBarCodeText));

            /* Start the extended information for reporting of barcodes */
            BOOL bOk = DTWAIN_InitExtImageInfo(g_CurrentSource);
            if ( !bOk )
            {
                /* No Extended Info, or there was an error */
                EndDialog(hDlg, 0);
                return FALSE;
            }

            HWND hWndBarCodes = GetDlgItem(hDlg, IDC_edBarCodes);
            char* pOrigText = szBarCodeText;
            DTWAIN_ARRAY aText;
            DTWAIN_ARRAY aType;
            DTWAIN_ARRAY aCount;

            /* Get the bar code count */
            bOk = DTWAIN_GetExtImageInfoData(g_CurrentSource, TWEI_BARCODECOUNT, &aCount);

            if (bOk && aCount && DTWAIN_ArrayGetCount(aCount) > 0)
            {
                LONG barCount;
                DTWAIN_ArrayGetAtLong(aCount, 0, &barCount);
                DTWAIN_ArrayDestroy(aCount);
                if (barCount == 0)
                {
                    EndDialog(hDlg, 0);

                    /* Release the memory */
                    DTWAIN_FreeExtImageInfo(g_CurrentSource);
                    return FALSE;
                }
                int nChars = wsprintfA(pOrigText, "Bar Code Count: %d\r\n\r\n", barCount);
                pOrigText += nChars;

                /* Get the bar code text, and the bar code type */
                bOk = DTWAIN_GetExtImageInfoData(g_CurrentSource, TWEI_BARCODETEXT, &aText);
                bOk = DTWAIN_GetExtImageInfoData(g_CurrentSource, TWEI_BARCODETYPE, &aType);
                LONG totalChars = 0;
                if (bOk)
                {
                    LONG i;
                    for (i = 0; i < barCount; ++i)
                    {
                        nChars = wsprintfA(pOrigText, "Bar Code %d:\r\n", i + 1);
                        pOrigText += nChars;
                        totalChars += nChars;
                        if (totalChars >= 100000)
                            break;

                        /* Get the bar code text associated with bar code i + 1 */
                        const char *oneString = DTWAIN_ArrayGetAtANSIStringPtr(aText, i);
                        nChars = wsprintfA(pOrigText, "     Text: %s\r\n", oneString);
                        pOrigText += nChars;
                        totalChars += nChars;
                        if (totalChars >= 100000)
                            break;
                        LONG nType = 0;
                        DTWAIN_ArrayGetAtLong(aType, i, &nType);
                        char szType[100];

                        /* Translate the bar code type to a string defined by the TWAIN specification*/
                        DTWAIN_GetTwainNameFromConstantExA(DTWAIN_CONSTANT_TWBT, nType, szType, 100);
                        nChars = wsprintfA(pOrigText, "     Type: %s\r\n\r\n", szType);
                        totalChars += nChars;
                        if (totalChars >= 100000)
                            break;
                        pOrigText += nChars;
                    }

                    /* Set the edit control to the text */
                    SendMessageA(hWndBarCodes, WM_SETTEXT, 0, (LPARAM)szBarCodeText);
                }
                DTWAIN_ArrayDestroy(aText);
                DTWAIN_ArrayDestroy(aType);
            }
            else
            {
                MessageBoxW(NULL, imageBarCodesErrorText, errorText, MB_OK);
                EndDialog(hDlg, 0);
                DTWAIN_FreeExtImageInfo(g_CurrentSource);
                return FALSE;
            }
            DTWAIN_FreeExtImageInfo(g_CurrentSource);
            return TRUE;
        }
        break;
        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch (nControl)
            {
                /* Quit the dialog */
            case IDOK:
            case IDCANCEL:
            {
                EndDialog(hDlg, 1);
            }
            break;
            }
        }
        break;
    }
    return FALSE;
}

LRESULT CALLBACK DisplayOptionsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            /* Populate the JPEG-XL path edit control */
            HWND hWndJXLPath = GetDlgItem(hDlg, IDC_edJXLPath);
            SetWindowText(hWndJXLPath, g_JPEGXLPath);
            return TRUE;
        }
        break;
        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch (nControl)
            {
               /* Quit the dialog */
                case IDOK:
                {
                    HWND hWndJXLPath = GetDlgItem(hDlg, IDC_edJXLPath);
                    GetWindowText(hWndJXLPath, g_JPEGXLPath, _MAX_PATH);
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                }
                break;

                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                    break;
            }
        }
        break;
    }
    return FALSE;
}

LRESULT CALLBACK DisplayCustomSelectProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            DTWAIN_ARRAY SourceArray = 0;
            DTWAIN_SOURCE CurSource;
            LONG lCount;
            LONG i;
            TCHAR szName[256];

            HWND hWndList = GetDlgItem(hDlg, IDC_lstSources);
            HWND hWndEdit = GetDlgItem(hDlg, IDC_edNumSources);
            DTWAIN_EnumSources( &SourceArray );
            lCount = DTWAIN_ArrayGetCount( SourceArray );
            if ( lCount <= 0 )
            {
                EndDialog(hDlg, 0);
                return FALSE;
            }

            wsprintf(szName, _T("%d"), (int)lCount);
            SetWindowText(hWndEdit, szName);

            for ( i = 0; i < lCount; i++ )
            {
                DTWAIN_ArrayGetAt( SourceArray, i, &CurSource);
                DTWAIN_GetSourceProductName(CurSource, szName, 255);
                SendMessage(hWndList, LB_ADDSTRING, 0, (LPARAM)szName);
            }

            SendMessage( hWndList, LB_SETCURSEL, 0, 0 );

            DTWAIN_ArrayDestroy( SourceArray );

            return TRUE;
        }

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch( nControl )
            {
                /* Quit the dialog */
                case IDOK:
                {
                    TCHAR szBuf[256];
                    DTWAIN_SOURCE tempSource;

                    HWND hWndList = GetDlgItem(hDlg, IDC_lstSources);
                    LRESULT nCurSel = SendMessage(hWndList, LB_GETCURSEL, 0, 0);
                    SendMessage(hWndList, LB_GETTEXT, nCurSel, (LPARAM)szBuf);
                    tempSource = DTWAIN_SelectSourceByName( szBuf );
                    if ( tempSource )
                    {
                        g_NamedSource = tempSource;
                        EndDialog(hDlg, LOWORD(wParam));
                    }
                    else
                    {
                        wchar_t lastErrorText[1024];
                        DTWAIN_GetErrorStringW(DTWAIN_GetLastError(), lastErrorText, 1024);
                        MessageBoxW(g_hWnd, lastErrorText, errorText, MB_ICONSTOP);
                    }
                }
                break;

                case IDCANCEL:
                    EndDialog(hDlg, LOWORD(wParam));
                    return TRUE;
                break;
            }
        }
        break;
    }
    return FALSE;
}

LRESULT CALLBACK DisplayAcquireSettingsProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    static HWND hWndFeeder;
    static HWND hWndDuplex;
    switch (message)
    {
        case WM_INITDIALOG:
        {
            hWndFeeder = GetDlgItem(hDlg, IDC_chkUseFeeder);
            hWndDuplex = GetDlgItem(hDlg, IDC_chkUseDuplex);

            EnableWindow(hWndFeeder, (DTWAIN_IsFeederSupported(g_CurrentSource) == TRUE));
            EnableWindow(hWndDuplex, (DTWAIN_IsDuplexSupported(g_CurrentSource) == TRUE));
            return TRUE;
        }
        break;

        case WM_COMMAND:
        {
            int nControl = LOWORD(wParam);
            int nNotification = HIWORD(wParam);

            switch( nControl )
            {
                /* Quit the dialog */
                case IDOK:
                {
                    LRESULT chkfeeder = SendMessage(hWndFeeder, BM_GETCHECK, 0, 0);
                    LRESULT chkDuplex = SendMessage(hWndDuplex, BM_GETCHECK, 0, 0);
                    DTWAIN_EnableFeeder(g_CurrentSource, chkfeeder?TRUE:FALSE);
                    DTWAIN_EnableDuplex(g_CurrentSource, chkDuplex?TRUE:FALSE);
                }
                case IDCANCEL:
                     EndDialog(hDlg, 1);
                break;

            }
        }
        break;
    }
    return FALSE;
}


// Message handler for about box.
LRESULT CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
        {
            char szBuf[1000];
            HWND hWndEdit = GetDlgItem(hDlg, IDC_edCopyright);
            DTWAIN_GetShortVersionStringA(szBuf, 100);
            SendMessageA(hDlg, WM_SETTEXT, 0, (LPARAM)szBuf);
            DTWAIN_GetVersionInfoA(szBuf, 1000);
            /* Edit controls need \r\n and not \n new lines. */
            HANDLE h = DTWAIN_ConvertToAPIStringA(szBuf);
            if (h)
            {
                LPCSTR pData = GlobalLock(h);
                SetWindowTextA(hWndEdit, pData);
                GlobalUnlock(h);
                GlobalFree(h);
            }
            return TRUE;
        }

        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
            {
                EndDialog(hDlg, LOWORD(wParam));
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void WaitLoop()
{
    if (DTWAIN_GetTwainMode() != DTWAIN_MODELESS)
        return;

    // When in DTWAIN_MODELESS mode, this application is responsible for the TWAIN loop
    // during when the source is enabled and acquiring images
    MSG msg;
    int val;
    while (((val = GetMessage (&msg, NULL, 0, 0)) != -1) // while there is a message
            && DTWAIN_IsSourceAcquiringEx(g_CurrentSource, FALSE)) // and the Source is acquiring
    {
        if ( val != 0 )
        {
            if ( !DTWAIN_IsTwainMsg(&msg) )  // send message to TWAIN if DTWAIN message
            {
                TranslateMessage (&msg);    // send message to app, not TWAIN
                DispatchMessage (&msg);
            }
        }
    }
}

void PromptUserToCorrectJxlInstallation(LONG lastError)
{
    wchar_t jxlError[2048] = {0};
    wchar_t* extraText = L"\r\n\r\nPlease install JPEG-XL components now (choose Help -> Options...) and select JPEG-XL again...";
    DTWAIN_GetErrorStringW(lastError, jxlError, 1024);
    wcscat(jxlError, extraText);
    MessageBoxW(g_hWnd, jxlError, errorText, MB_OKCANCEL);
}

LRESULT CALLBACK TwainCallbackProc(WPARAM wParam, LPARAM lParam, LONG_PTR UserData)
{
    static int pdf_page_count = 1;
    switch (wParam)
    {
        case DTWAIN_TN_ACQUIRESTARTED:
            bPageOK = TRUE;
            pdf_page_count = 1;
        break;

        case DTWAIN_TN_TRANSFERDONE:
        {
            BOOL showBarCodes = GetToggleMenuState(IDM_SHOW_BARCODEINFO) && IsMenuItemEnabled(IDM_SHOW_BARCODEINFO);
            if (showBarCodes)
                DisplayBarCodeInfo();
        }
        break;

        /* See if we want to keep the DIB */
        case DTWAIN_TN_QUERYPAGEDISCARD:
        {
            LRESULT retVal;

            /* First let's see if menu option is checked */
            BOOL showPreview = GetToggleMenuState(IDM_SHOW_PREVIEW);
            if (!showPreview)
                return 1;

            /* Display the acquire DIB to the user and see if the image is to be kept */
            retVal = (DisplayOneDibPage(g_hInstance, DTWAIN_GetCurrentAcquiredImage(g_CurrentSource), IDD_dlgDib, g_hWnd) == IDCANCEL)?0:1;
            return retVal;   // return this back to DTWAIN
        }
        break;

        /* If this is a PDF file, this code will put a page stamp on this page */
        case DTWAIN_TN_FILEPAGESAVING:
        {
            if (g_FileType == DTWAIN_PDFMULTI && g_StampPages)
            {
                /* Set the text to "Page x*, where x is the current page count */
                TCHAR text[100];
                wsprintf(text, _T("Page %d"), pdf_page_count);

                /* Change the text in the PDF Text Element that was added to the source */
                /* This will "automatically" set the PDF text to "Page x" for each page */
                DTWAIN_SetPDFTextElementString(g_PDFTextElement, text, DTWAIN_PDFTEXTELEMENT_TEXT);

                /* Increment the page count*/
                ++pdf_page_count;
            }
            return 1;
        }

    case DTWAIN_TN_FILEPAGESAVEERROR:
            MessageBoxW(NULL, imagePageSaveErrorText, errorText, MB_ICONSTOP);
            bPageOK = FALSE;
            return 1;
        break;

        case DTWAIN_TN_FILESAVEERROR:
            MessageBoxW(NULL, imageFileSaveErrorText, errorText, MB_ICONSTOP);
            return 1;
        break;

        case DTWAIN_TN_BLANKPAGEDISCARDED1:
            MessageBoxW(NULL, blankPageDiscardedText, infoText, MB_ICONSTOP);
        break;

        case DTWAIN_TN_BLANKPAGEDISCARDED2:
            MessageBoxW(NULL, blankPageDiscardedText, infoText, MB_ICONSTOP);
        break;

        case DTWAIN_TN_FILESAVEOK:
            bPageOK = TRUE;
            return 1;

        case DTWAIN_TN_PAGECONTINUE:
            if ( !bPageOK ) 
            {
                int nAnswer = MessageBoxW(NULL, imageFileSaveErrorText, errorText, MB_YESNO);
                if (nAnswer == IDNO)
                    return FALSE;
                bPageOK = TRUE;
            }
    }
    return 1;
}

void EnableAllMenuItems(BOOL bEnable)
{
    const int numItems = sizeof(g_AllMenuItems) / sizeof(g_AllMenuItems[0]);
    int i = 0;
    UINT nOptions;
    if (!bEnable)
        nOptions = MF_BYCOMMAND | MF_GRAYED;
    else
        nOptions = MF_BYCOMMAND | MF_ENABLED;
    EnableMenuItem(g_Menu, IDC_DTWDEMO, nOptions);
    for (i = 0; i < numItems; ++i)
        EnableMenuItem(g_Menu, g_AllMenuItems[i], nOptions);
    EnableBarcodeMenuItem(g_CurrentSource);
    EnableFileXFerMenuItems(g_CurrentSource, bEnable);
    EnableMenuItem(g_Menu, IDM_ACQUIRETEST_USEGETMESSAGE, nOptions);
}

void DisableFileXFerSubItems()
{
    // First, disable all the menu items here
    HMENU mainMenu = GetMenu(g_hWnd);
    HMENU hSubMenu = GetSubMenu(mainMenu, 1);
    HMENU hSubMenu2 = GetSubMenu(hSubMenu, 3);
    UINT i;
    for (i = nFirstAcquireSourceID; i <= nLastAcquireSourceID; ++i)
        EnableMenuItem(hSubMenu2, i, MF_BYCOMMAND | MF_GRAYED);
}

void EnableBarcodeMenuItem(DTWAIN_SOURCE source)
{
    EnableMenuItem(g_Menu, IDM_SHOW_BARCODEINFO, MF_BYCOMMAND | MF_GRAYED);
    if (DTWAIN_IsExtImageInfoSupported(source))
    {
        if (DTWAIN_IsBarcodeSupported(source, DTWAIN_ANYSUPPORT))
            EnableMenuItem(g_Menu, IDM_SHOW_BARCODEINFO, MF_BYCOMMAND | MF_ENABLED);
    }
}

void EnableFileXFerMenuItems(DTWAIN_SOURCE source, BOOL bEnable)
{
    HMENU mainMenu = GetMenu(g_hWnd);
    HMENU hSubMenu = GetSubMenu(mainMenu, 1);
    HMENU hSubMenu2 = GetSubMenu(hSubMenu, 3);

    if (bEnable)
    {
        EnableMenuItem(hSubMenu, 2, MF_BYPOSITION | MF_ENABLED);
        EnableMenuItem(hSubMenu, 3, MF_BYPOSITION | MF_ENABLED);
    }
    else
    {
        EnableMenuItem(hSubMenu, 2, MF_BYPOSITION | MF_GRAYED);
        EnableMenuItem(hSubMenu, 3, MF_BYPOSITION | MF_GRAYED);
    }

    if (source && bEnable)
    {
        // Now enable the Source mode file xfers by querying the Source as to 
        // what is available
        if (!DTWAIN_IsFileXferSupported(source, DTWAIN_ANYSUPPORT))
        {
            EnableMenuItem(hSubMenu, 3, MF_BYCOMMAND | MF_GRAYED);
        }
        else
        {
            DTWAIN_ARRAY arrFileTypes = NULL;
            LONG nCount = 0;
            LONG i = 0;
            LONG fileType;

            // First, disable all the submenu items here
            DisableFileXFerSubItems();

            // Now enable the subitems of the file xfer support
            arrFileTypes = DTWAIN_EnumFileXferFormatsEx(source);
            nCount = DTWAIN_ArrayGetCount(arrFileTypes);
            for (i = 0; i < nCount; ++i)
            {
                UINT nFound = 0;
                UINT curId = 0;
                DTWAIN_ArrayGetAtLong(arrFileTypes, i, &fileType);
                for (nFound = nFirstAcquireSourceID; nFound <= nLastAcquireSourceID; ++nFound, ++curId)
                {
                    if (g_allDTWAINFileTypes[curId].dtwainType == fileType)
                    {
                        EnableMenuItem(hSubMenu2, curId, MF_BYPOSITION | MF_ENABLED);
                        break;
                    }
                }
            }
            DTWAIN_ArrayDestroy(arrFileTypes);
        }
    }
}

BOOL IsAcquirePDFEncrypted(int PDFType)
{
    switch (PDFType)
    {
        case IDM_ACQUIREFILE_PDF_RC4_40BIT:     
        case IDM_ACQUIREFILE_PDF_RC4_128BIT:
        case IDM_ACQUIREFILE_PDF_AES_128BIT:
        case IDM_ACQUIREFILE_PDF_AES_256BIT:
            return TRUE;
    }
    return FALSE;
}

BOOL IsAcquirePDF(int PDFType)
{
    switch (PDFType)
    {
        case IDM_ACQUIREFILE_PDF:
        case IDM_ACQUIREFILE_PDF_ASCII85:
        case IDM_ACQUIREFILE_PDF_RC4_40BIT:
        case IDM_ACQUIREFILE_PDF_RC4_128BIT:
        case IDM_ACQUIREFILE_PDF_AES_128BIT:
        case IDM_ACQUIREFILE_PDF_AES_256BIT:
            return TRUE;
    }
    return FALSE;
}

void ReloadCustomStrings()
{
    DTWAIN_GetResourceStringW(DTWAIN_RESOURCE_ERROR_TEXT, errorText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_RESOURCE_INFORMATION_TEXT, infoText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_ERR_BLANKNAMEDETECTED, blankNameText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_RESOURCE_IMAGESACQUIRED_TEXT, imagesAcquiredText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_RESOURCE_BLANKPAGEDISCARDED_TEXT, blankPageDiscardedText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_ERR_IMAGEPAGESAVE, imagePageSaveErrorText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_ERR_IMAGEFILESAVE, imageFileSaveErrorText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_ERR_NOBARCODESFOUND, imageBarCodesErrorText, 100);
    DTWAIN_GetResourceStringW(DTWAIN_ERR_SOURCE_ACQUIRING, sourceAcquiringErrorText, 100);
}