/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2025] Media Design School
File Name : StringFormatter.h
Description : 'StringFormatter' helper header file
Author : Sione Akauola
Mail : sione.akauola@mds.ac.nz
**************************************************************************/
#pragma once
#include <string>

class StringFormatter
{
public:
	StringFormatter() = delete;
	~StringFormatter() = default;

	// @returns Lowercase version of alphabetic characters
	static char ToLower(char _char);

	// @returns If the character IS an empty space
	static bool IsSpace(char _char);

	// @returns No spaces, all lowercase version of a string
	static std::string NormalizeString(const std::string& _string);

	// @returns A string with no spaces before or after it
	static std::string TrimString(const std::string& _string);

	// @returns A string with no whitespaces in it
	static std::string SpacelessString(const std::string& _string);
};
