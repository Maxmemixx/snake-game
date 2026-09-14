#ifndef CUSTOMEXCEPTION_H
#define CUSTOMEXCEPTION_H

#include <stdexcept>
#include <string>

class CustomException : public std::runtime_error 
{
public:
    explicit CustomException(const std::string& message) //Constructor that takes a string as an argument
        : std::runtime_error(message) {} //Initializes the base class with provided message
};

#endif
