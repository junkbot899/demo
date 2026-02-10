#include "__05__console.h"

void console_ansi_char_enable(void) {
	HANDLE handle_out = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dw_mode = 0;
	GetConsoleMode(handle_out, &dw_mode);
	dw_mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(handle_out, dw_mode);
}

void console_app(app_t* app) {
	HWND consoleWindow = GetConsoleWindow();
	switch(app->console_status) {
		case -1:
			AllocConsole();
			SetConsoleTitle("App Console");
			freopen("CONOUT$", "w", stdout);
			freopen("CONIN$", "r", stdin);
			console_ansi_char_enable();
		case 0:
			ShowWindow(consoleWindow, SW_SHOW);
			app->console_status = 1;
			break;
		case 1:
			ShowWindow(consoleWindow, SW_HIDE);
			app->console_status = 0;
	}
}
