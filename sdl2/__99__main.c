#include "__03__app_init.h"
#include "__05__console.h"
#include "__12__loop.h"
#include "__13__terminate.h"

int main(int argc, char** argv) {
	app_t app = app_init();
	console_app(&app);
	loop(&app);
	terminate(&app);
	return 0;
}
