/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : StringFormatter.cpp
Description : 'StringFormatter' helper definitions .cpp file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#include "StringFormatter.h"

#include <iostream>

char StringFormatter::ToLower(char _char)
{
    // IF '_char' is within uppercase ASCII range (65 - 90)
    if (_char >= 'A' && _char <= 'Z')
    {
        // Convert '_char' to its lowercase counterpart
        return _char + 32;
    }

    return _char;
}

bool StringFormatter::IsSpace(char _char)
{
    return (_char == ' ');
}


std::string StringFormatter::NormalizeString(const std::string& _string)
{
    std::string normalizedString = "";

    // Pre-allocate memory for 'normalizedString' of '_string' size
    normalizedString.reserve(_string.size());

    for (char letter : _string)
    {
        if (!StringFormatter::IsSpace(letter))
        {
            if (letter >= 'A' && letter <= 'Z')
            {
                // Create a no spaces, all lowercase version of '_string'
                normalizedString += StringFormatter::ToLower(letter);
            }
            else
            {
                normalizedString += letter;
            }
        }
    }

    return normalizedString;
}

std::string StringFormatter::TrimString(const std::string& _string)
{
    size_t stringStartPosition = _string.find_first_not_of(" \t\n");
    size_t stringEndPosition = _string.find_last_not_of(" \t\n");

    if (stringStartPosition == std::string::npos
        || stringEndPosition == std::string::npos)
    {
        std::cout << "Error: \"StringFormatter::TrimString\" - No text in string detected, returning empty string.\n\n";
        return "";
    }

    std::string trimmedString = _string.substr
    (
        stringStartPosition,
        (stringEndPosition - stringStartPosition) + 1
    );

    return trimmedString;
}

std::string StringFormatter::SpacelessString(const std::string& _string)
{
    std::string spacelessString = "";
    spacelessString.reserve(_string.size());

    for (char letter : _string)
    {
        if (!StringFormatter::IsSpace(letter))
        {
            spacelessString += letter;
        }
    }

    return spacelessString;
}
