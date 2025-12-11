#include "window.h"
#include <iostream>
#include <fstream>

void get_image_size(std::string&, int&, int&);
void generate_image(std::ifstream&, Window&);

int main(int argc, char* argv[]){
    
    std::string file_path;
    if(argc > 1) file_path = argv[1];

    std::ifstream image_file;

    image_file.open(file_path, std::ios_base::out | std::ios_base::hex);
    std::string version;
    std::string raw_size;
    std::string max_color;
    std::string data;
    int width, height;
    if(image_file.is_open()){
        getline(image_file, version);
        getline(image_file, raw_size);
        get_image_size(raw_size, width, height);
        getline(image_file, max_color);

        
        Window w = w.getInstance();
        w.init(width,height);
        generate_image(image_file, w);
        w.loop();
        w.destroy();
    }

    return 0;
}


void generate_image(std::ifstream& image_file, Window& window){

    char buff[3];
    char c;
    int x =0, y=0, i = 0;
   
    while (image_file.get(c)){

        if(i >= 3){
            i = 0;
            window.set_pixel(x,y,buff[0],buff[1],buff[2]);
            ++x;
            if(x == window.get_width()){
                x = 0;
                ++y;
            }
        }

        if(i < 3){
            buff[i] = c;
            ++i;
        }   
   
    }      
    window.update();     
}


void get_image_size(std::string& raw_size, int& width, int& height){
    std::string w, h;
    bool passed = false;
    for(auto ch: raw_size){
        if(ch == ' '){
            passed = true;
            continue;
        }
        if(passed) h+=ch;
        else w+=ch; 
    }
    width = std::stoi(w);
    height = std::stoi(h);
}
