/*
// MsgBox
//
// Criação: 77 77 7777
// Atualização: 777 77 7777
//
// Descrição: Será que eu vou ser o primeiro cara a fazer um mod de matar a lucia e ficar com a mandy no GTA6?
*/

//#define WIN32_LEAN_AND_MEAN
//#include <windows.h>
//#include <sstream>
//using std::stringstream;

// inclui tipos básicos e funções da API Win32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include "Resources.h"

// protótipo do procedimento da janela
LRESULT CALLBACK WinProc(HWND, UINT, WPARAM, LPARAM);

//--------------------------------------------------------------------------------

// programa principal
int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
    HWND         hwnd                                                                ;   // identificador da janela
    MSG          msg                                                                 ;  // mensagem
    WNDCLASS     wndclass                                                            ; // classe da janela
                                                                                        
    wndclass.style             = CS_HREDRAW | CS_VREDRAW                             ;          // Quando redimensionada se redesenhar
    wndclass.lpfnWndProc       = WinProc                                             ;         // A função que vai tratar as mensagens enviadas para a janela se chama WinProc
    wndclass.cbClsExtra        = 0                                                   ;        //
    wndclass.cbWndExtra        = 0                                                   ;       //
    wndclass.hInstance         =             hInstance                               ;      // Identificador da aplicação
    wndclass.hIcon             = LoadIcon(   hInstance, MAKEINTRESOURCE(IDI_ICON))   ;     // LoadIcon(NULL, IDI_APPLICATION); // Icone da aplicação IDI_APPLICATION é um icone padrão
    wndclass.hCursor           = LoadCursor( hInstance, MAKEINTRESOURCE(IDC_CURSOR)) ;    // LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground     = (HBRUSH)GetStockObject(WHITE_BRUSH)                 ;   // cor de fundo da janela
    wndclass.lpszMenuName      = NULL                                                ;  // Vai ter menu na janela? não = NULL
    wndclass.lpszClassName     = "BasicWindow"                                       ; // Esse nome vai ser usado na hora de criar uma janela

    // Registrando a classe "BasicWindow"
    if (!RegisterClass(&wndclass))
    {
        MessageBox(NULL, "Erro na criação da janela!", "Aplicação", MB_ICONERROR);
        return 0;
    }

    int windowWidth     = 960                                                   ;  //GetSystemMetrics(SM_CXSCREEN);
    int windowHeight    = 540                                                   ; //GetSystemMetrics(SM_CYSCREEN);
    int windowPosX      = GetSystemMetrics(SM_CXSCREEN) / 2 - windowWidth / 2   ;
    int windowPosY      = GetSystemMetrics(SM_CYSCREEN) / 2 - windowHeight / 2  ;

    // Criando uma janela baseada na classe "BasicWindow" 
    hwnd = CreateWindowEx
    (
           NULL                        ,                     // Estilos extras
           "BasicWindow"               ,                    // classe da janela
           "Aplicação"                 ,                   // título da janela
           WS_OVERLAPPED | WS_SYSMENU  ,                  // estilo da janela
           windowPosX                  ,                 // posição x inicial
           windowPosY                  ,                // posição y inicial
           windowWidth                 ,               // largura inicial
           windowHeight                ,              // altura inicial
           NULL                        ,             // identificador da janela pai
           NULL                        ,            // identificador do menu
           hInstance                   ,           // identificador da aplicação
           NULL                                   //
    );                                           // parâmetros de criação

    // o retangulo com o tamanho da area do cliente desejada
    RECT winRect = { 0, 0, windowWidth, windowHeight };
    
    // ajuste do tamanho da janela
    AdjustWindowRectEx
    (
        &winRect               ,
        GetWindowStyle(hwnd)   ,
        GetMenu(hwnd) != NULL  ,
        GetWindowExStyle(hwnd)
    );

    // usado para centralizar janela na tela
    windowPosX = (GetSystemMetrics(SM_CXSCREEN) / 2) - ((winRect.right - winRect.left) / 2);
    windowPosY = (GetSystemMetrics(SM_CYSCREEN) / 2) - ((winRect.bottom - winRect.top) / 2);

    MoveWindow
    (
        hwnd                          ,
        windowPosX                    ,
        windowPosY                    ,
        winRect.right - winRect.left  ,
        winRect.bottom - winRect.top  ,
        TRUE
    );

    // Mostra e atualiza a janela
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

      // - Defina uma Window Class Name
     // - Registre a Window Class Name
    // - Crie uma janela beasada na Window Class Name

    // Tratamento de mensagens destinadas a janela da aplicação
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);  // Traduzir
        DispatchMessage(&msg) ; // Envia a mensagem para ser processada no WinProc
    }

    // fim do programa
    return int(msg.wParam);
}

//-------------------------------------------------------------------------------

// procedimento da janela
LRESULT CALLBACK WinProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    HDC         hdc  ;       // representa o dispositivo gráfico
    PAINTSTRUCT ps   ;      // guarda região invalidada da janela
    RECT        rect ;     // região retângular

    switch (message)
    {

    // Toda vez que eu redimensionar a janela o Windows vai recerber a mensagem WM_PAINT
    case WM_PAINT:

        // Pega o contexto do dispositivo
        hdc = BeginPaint(
            hwnd, 
            &ps // Região da janela que precisa ser repintado
        );

        GetClientRect(hwnd, &rect); // Area que eu posso usar
        DrawText(hdc, "Texto centralizado", -1, &rect, DT_SINGLELINE | DT_CENTER | DT_VCENTER); // Toda vez que redesenhar a janela vai ser escrito no meio

        // Libera o contexto do dispositivo
        EndPaint(hwnd, &ps);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0); // Sair da aplicação com o codigo de erro 0 (nenhum erro)
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam); // Quando eu não trato todas as mensagens, essa função faz um tratamento padrão para mensagens não tratadas
}

//-------------------------------------------------------------------------------

/*
int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
	int resp = MessageBox(NULL,
		"Vamos calcular o tamanho da tela?",
		"Mensagem",
		MB_YESNO | MB_DEFBUTTON2 | MB_ICONQUESTION);

	if (resp == IDYES)
	{
		int csScreen = GetSystemMetrics(SM_CXSCREEN);
		int cyScreen = GetSystemMetrics(SM_CYSCREEN);

		stringstream text;
		text << "Resolução: " << csScreen << " x " << cyScreen;

		MessageBox(NULL,
			text.str().c_str(),
			"Tamanho da tela",
			MB_OK | MB_ICONINFORMATION);
	}
	else {
		MessageBox(NULL,
			"",
			"Tamanho da tela",
			MB_OK | MB_ICONINFORMATION);
	}

	return 0;
}
*/

//#include <windows.h>
//int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow) {
//	MessageBox(NULL, "Hello World", "Mensagem", 0);
//	return 0;
//}
