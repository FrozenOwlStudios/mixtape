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
//                                             CARTESIAN 
//==================================================================================================
typedef struct CartesianF_s{
    float x;
    float y;
}CartesianF;

CartesianF cartesianf_add(CartesianF a, CartesianF b){
    CartesianF result = {.x=a.x+b.x, .y=a.y+b.y};
    return result;
}

typedef struct CartesianI_s{
    float x;
    float y;
}CartesianI;

//==================================================================================================
//                                             GAME MODEL 
//==================================================================================================

typedef struct Ball_s{
    CartesianF pos;
    CartesianF force;
    float mass;
}Ball;


// MODEL GLOBALS
Ball ball;

void reset_model(){
    ball.pos.x = WINDOW_WIDTH/2;
    ball.pos.y = WINDOW_HEIGHT/2;
    ball.mass = 100;
    ball.force.x = 10;
    ball.force.y = 10;
}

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
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw a rectangle for the ball object
    SDL_Rect ball_rect = {
        (int)ball.pos.x,
        (int)ball.pos.y,
        10,
        10
    };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &ball_rect);

    SDL_RenderPresent(renderer);
}
//==================================================================================================
//                                                MAIN 
//==================================================================================================
int main(int argc, char **argv){
    initialize_interface();
    reset_model();
    while(handle_events()){
        update_model();
        update_display();
    }
    cleanup_interface();
    return EXIT_SUCCESS;
}
