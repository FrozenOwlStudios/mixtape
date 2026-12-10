//==================================================================================================
//                                             INCLUDES
//==================================================================================================
#include <stdlib.h>
#include <stdbool.h>
#include <stdarg.h> // Allows use of varadic (variable argument count) functions
#include <SDL2/SDL.h>

//==================================================================================================
//                                            CONFIGURATION 
//==================================================================================================
#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 600
#define WINDOW_NAME "NOTPONG"

#define UI_FIRST_AVAILABLE_RENDERER -1
#define UI_RENDERER_FLAGS SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC

//==================================================================================================
//                                           UTILITY FUNCTIONS 
//==================================================================================================

void panic(const char* formatted_str, ...){
    va_list args;
    va_start(args, formatted_str);
    vfprintf(stderr, formatted_str, args);
    va_end(args);
    SDL_Quit();
    exit(EXIT_FAILURE); 
}
//==================================================================================================
//                                             GAME MODEL 
//==================================================================================================

bool update_model(){
    return true;
}
//==================================================================================================
//                                           USER INTERFACE 
//==================================================================================================
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;


void initialize_interface(){
    if(SDL_Init(SDL_INIT_VIDEO) != 0){
        panic("Error when initializing SDL: %s", SDL_GetError());
    }

    window = SDL_CreateWindow(WINDOW_NAME,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,WINDOW_WIDTH,WINDOW_HEIGHT,SDL_WINDOW_SHOWN);
    if(!window){
        panic("Error when creating window: %s", SDL_GetError());
    }

    renderer = SDL_CreateRenderer(window,UI_FIRST_AVAILABLE_RENDERER,UI_RENDERER_FLAGS);
    if(!renderer){
        SDL_DestroyWindow(window);
        panic("Error when creating renderer: %s", SDL_GetError());
    }

}

void cleanup_interface() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

bool handle_events(){
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                return false;
            case SDL_KEYDOWN:
                switch (event.key.keysym.sym){
                    case SDLK_ESCAPE:
                        return false;
                }
                break;
        }
    }
    return true;
}

void update_display(){
}
//==================================================================================================
//                                                MAIN 
//==================================================================================================
int main(int argc, char **argv){
    initialize_interface();
    while(handle_events()){
        update_model();
        update_display();
    }
    cleanup_interface();
    return EXIT_SUCCESS;
}
