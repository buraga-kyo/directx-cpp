/*
// MsgBox
//
// Criação: 77 77 7777
// Atualização: 777 77 7777
//
// Descrição: Será que eu vou ser o primeiro cara a fazer um mod de matar a lucia e ficar com a mandy no GTA6?
*/

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <sstream>
using std::stringstream;

// ---------------------------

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
			"GTA6 é um simulador de namorado trouxa ou the sims ultra realista?",
			"Lucia vai se fuder eu quero ficar com a Mandy",
			MB_OK | MB_ICONINFORMATION);
	}

	return 0;
}

//#include <windows.h>
//int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow) {
//	MessageBox(NULL, "Hello World", "Mensagem", 0);
//	return 0;
//}
