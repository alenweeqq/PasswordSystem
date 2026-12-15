#include "Application.h"

#include <iostream>
#include <exception>

int main(){
    try{
        Application app("resources/common_passwords.txt");
        app.run();
    }
    catch (const std::exception& error){
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}