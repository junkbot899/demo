#include "__01__app_function.h"

void app_function_quit(app_t* app) {
	printf("[key = q, QUIT]\n");
	app->quit = 1;
}

void app_function_test(app_t* app) {
	printf("[button = test]\n");
}
