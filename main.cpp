#include "window.h"
#include <iostream>

int main(int argc, char* argv[]){
    
    std::cout << argv[0] << std::endl;
    Window w = w.getInstance();
    w.init(800,600);
    w.loop();
    w.destroy();

    
    

    

    return 0;
}
