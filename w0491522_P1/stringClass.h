#pragma once
#include <iostream>
#include <string.h>
#include <algorithm>

using namespace std;

class stringClass
{
public:
	stringClass();				// default constructor
	stringClass(const char*);			// constructor with char* parameter
	~stringClass();				// destructor
	stringClass(stringClass&);	// copy constructor
	int Stringlen();			// return the length of the string	
	stringClass operator+(stringClass&);	// overload the + operator to concatenate two strings
	stringClass operator+(const char*);
	friend stringClass operator+(const char*, stringClass&);	// overload the + operator to concatenate a char* and a string
	stringClass& operator=(stringClass&);	// overload the = operator to assign one string to another
	stringClass findandreplace(const char*, const char*);		// find and replace a substring in the string
	stringClass removefromString();		// remove a substring from the string
	stringClass insertString(const char*);			// insert a substring into the string
	friend istream& operator>>(istream&, stringClass&);	// overload the >> operator to input a string
	friend ostream& operator<<(ostream&, stringClass&);	// overload the << operator to output a string
	friend bool operator==(stringClass&, stringClass&);	// overload the == operator to compare two strings
	stringClass sortable(stringClass&);			// return a new string with the words sorted alphabetically
	// other member functions as needed
private:
	char* _str;					// string
};

