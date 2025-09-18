// EjemploCombobox.cpp : Define el punto de entrada de la aplicación.
//

#include "framework.h"
#include "EjemploCombobox.h"
#include <shellapi.h>

#define MAX_LOADSTRING 100

// Variables globales:
HINSTANCE hInst;                                // instancia actual
WCHAR szTitle[MAX_LOADSTRING];                  // Texto de la barra de título
WCHAR szWindowClass[MAX_LOADSTRING];            // nombre de clase de la ventana principal

// Declaraciones de funciones adelantadas incluidas en este módulo de código:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

void LaunchGame()
{
	// Search and launch the game executable
	ShellExecute(NULL, L"open", L"raylib-quickstart.exe", NULL, NULL, SW_SHOWNORMAL);
	// Close the launcher after launching the game
	exit(0);
}

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Colocar código aquí.

    // Inicializar cadenas globales
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_EJEMPLOCOMBOBOX, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Realizar la inicialización de la aplicación:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_EJEMPLOCOMBOBOX));

    MSG msg;

    // Bucle principal de mensajes:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCIÓN: MyRegisterClass()
//
//  PROPÓSITO: Registra la clase de ventana.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_EJEMPLOCOMBOBOX));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    //wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
	wcex.hbrBackground = (HBRUSH)(CreateSolidBrush(RGB(217, 217, 155))); // Light beige background
    //wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_EJEMPLOCOMBOBOX);
	// Removes menus from window like File, Edit, About...
	wcex.lpszMenuName = NULL;
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCIÓN: InitInstance(HINSTANCE, int)
//
//   PROPÓSITO: Guarda el identificador de instancia y crea la ventana principal
//
//   COMENTARIOS:
//
//        En esta función, se guarda el identificador de instancia en una variable común y
//        se crea y muestra la ventana principal del programa.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Almacenar identificador de instancia en una variable global

   // Window size
   int windowWidth = 500;
   int windowHeight = 600;

   int desktopWidth = GetSystemMetrics(SM_CXSCREEN);
   int desktopHeight = GetSystemMetrics(SM_CYSCREEN);

   // Centered window and without frame
   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_POPUP,
      desktopWidth/2 - windowWidth/2,
      desktopHeight/2 - windowHeight/2,
	  windowWidth,
	  windowHeight,
      nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   // Create window controls
   // add a label
   HWND labelInstruction = CreateWindowEx(
       0,
       L"STATIC",
       L"Launcher TileRPG",
       WS_CHILD | WS_VISIBLE | SS_CENTER,
       50, 20, 300, 20,
       hWnd,
       NULL,
       hInstance,
       NULL
   );

   // add a combobox
   HWND hComboBox = CreateWindowEx(
       0,
	   L"COMBOBOX",             // Predefined class; Unicode assumed
	   NULL,                    // No initial text
	   WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,        // Styles
	   50, 60, 200, 200,        // x, y, width, height
	   hWnd,                    // parent window
	   (HMENU)IDC_COMBOBOX1,    // control ID
       hInstance,
       NULL
   );

   // Add items to combobox
   TCHAR items[5][16] = {
        L"Manzana",
        L"Naranja",
		L"Frambuesa",
        L"Uva",
        L"Mango"
   };

   for (int i = 0; i < 5; i++) {
       SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)items[i]);
   }

   // label to show info miscellaneous
   HWND labelInfo = CreateWindowEx(
       0,
       L"STATIC",
       L"Selecciona una fruta",
       WS_CHILD | WS_VISIBLE | SS_CENTER,
       50, 120, 300, 20,
       hWnd,
       (HMENU)IDC_LABEL_INFO,
       hInstance,
       NULL
   );

   // Button to launch the game
   HWND buttonLaunchGame = CreateWindowEx(
       0,
       L"BUTTON",
       L"Launch Game",
       WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
       50, 160, 100, 30,
       hWnd,
       (HMENU)IDC_BUTTON_LAUNCHGAME,
       hInstance,
       NULL
   );

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  FUNCIÓN: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PROPÓSITO: Procesa mensajes de la ventana principal.
//
//  WM_COMMAND  - procesar el menú de aplicaciones
//  WM_PAINT    - Pintar la ventana principal
//  WM_DESTROY  - publicar un mensaje de salida y volver
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) // Close the window when Escape key is pressed
        {
            DestroyWindow(hWnd);
        }
		break;
    case WM_COMMAND:
        {
		// Case when an item is selected in the combobox
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
			// Obtain inex of selected item
			int itemIndex = SendMessage((HWND)lParam, CB_GETCURSEL, 0, 0);
			// Obtain text of selected item based on index
            TCHAR selectedText[64]; // Increased buffer size to 64
			SendMessage((HWND)lParam, CB_GETLBTEXT, itemIndex, (LPARAM)selectedText);
			// Update label with selected item text
			HWND labelInfo = GetDlgItem(hWnd, IDC_LABEL_INFO);
			SetWindowText(labelInfo, selectedText);
			return 0;
        }

		// Case when the launch game button is clicked
        if (LOWORD(wParam) == IDC_BUTTON_LAUNCHGAME)
        {
			LaunchGame();
        }
            int wmId = LOWORD(wParam);
            // Analizar las selecciones de menú:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Agregar cualquier código de dibujo que use hDC aquí...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Controlador de mensajes del cuadro Acerca de.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
