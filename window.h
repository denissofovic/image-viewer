#pragma once
#include<SDL.h>
#include <iostream>


class Window{
private:
    int _width;
    int _height;
    SDL_Window* _win = nullptr;
    SDL_Surface* _area = nullptr;


    Window(){};


public:
    static Window& getInstance(){
        static Window window;
        return window;
    }

    inline const int get_width(){return _width;};
    inline const int get_height(){return _height;};

    void init(int width, int height){
        _width = width;
        _height = height;
        SDL_Init(SDL_INIT_VIDEO);
        _win = SDL_CreateWindow("Image viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
        _area = SDL_GetWindowSurface(_win);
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

    void set_pixel(int x, int y, int red, int green, int blue){
        SDL_Rect pixel = SDL_Rect{x,y,1,1};
        auto color = SDL_MapRGB(_area->format, red, green, blue);
        SDL_FillRect(_area, &pixel, color);
    }

    void update(){
        SDL_UpdateWindowSurface(_win);
    }
    
    void destroy(){
        SDL_DestroyWindow(_win);
        SDL_Quit();
    }



    
};