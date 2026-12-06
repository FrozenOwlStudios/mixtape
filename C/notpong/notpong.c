//==================================================================================================
//                                             INCLUDES
//==================================================================================================
#include <stdlib.h>
#include <stdarg.h> // Allows use of varadic (variable argument count) functions
#include <SDL2/SDL.h>

//==================================================================================================
//                                            CONFIGURATION 
//==================================================================================================
#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 600

//==================================================================================================
//                                           UTILITY FUNCTIONS 
//==================================================================================================

void painc(const char* formatted_str, ...){
    va_list args;
    va_start(args, formatted_str);
    vfprintf(stderr, formatted_str, args);
    va_end(args);
    exit(EXIT_FAILURE); 
}

int main(int argc, char **argv){
    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        return 1;
    }
    painc("Panic test: %d %s\n", 12, "abcd");
    return 0;
}
