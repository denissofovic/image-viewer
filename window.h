#pragma once
#include<SDL.h>

class Window{
private:
    int _width;
    int _height;
    SDL_Window* _win = nullptr;
    SDL_Renderer* _ren = nullptr;


    Window(){};


public:
    static Window& getInstance(){
        static Window window;
        return window;
    }

    void init(int width, int height){
        _width = width;
        _height = height;
        SDL_Init(SDL_INIT_VIDEO);
        SDL_CreateWindowAndRenderer(width, height, 0, &_win, &_ren);
        SDL_RenderClear(_ren);
    }

    void loop(){
        bool quit = false;
        SDL_Event e;
        while( !quit ){

            while( SDL_PollEvent( &e ) != 0 ){ 
                if( e.type == SDL_QUIT ) quit = true;
            }
        }
    }  
    
    void destroy(){
        SDL_DestroyRenderer(_ren);
        SDL_DestroyWindow(_win);
        SDL_Quit();
    }



    
};