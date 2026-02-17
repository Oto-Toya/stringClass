#include "stringClass.h"

// ============================================================================
// CONSTRUCTORS AND DESTRUCTORS
// ============================================================================

// Default constructor - initializes _str to nullptr
stringClass::stringClass()
{
	cout << "Default constructor called - pointer set to null" << endl;
	_str = nullptr;
}

// Constructor with char* parameter - allocates memory and copies the input string
stringClass::stringClass(const char* word)
{
	cout << "Constructor with char* parameter called - pointer set to char*" << endl;
	_str = new char[strlen(word) + 1];				// Allocate memory for the string (+1 for null terminator)
	strncpy_s(_str, (strlen(word) + 1), word, strlen(word));	// Copy the input string to the member variable
}

// Destructor - deallocates the dynamically allocated memory
stringClass::~stringClass()
{
	cout << "Destructor called - pointer deleted" << endl;
	delete[] _str;		// Deallocate memory to prevent memory leaks
}

// Copy constructor - creates a new stringClass object with a copy of another stringClass object's string
stringClass::stringClass(const stringClass& copy)
{
	cout << "Copy construtor called - pointer set to char*" << endl;
	_str = new char[strlen(copy._str) + 1];			// Allocate memory for the new string based on the length of the string in the copy object
	strncpy_s(_str, (strlen(copy._str) + 1), copy._str, strlen(copy._str));		// Copy the string from the copy object to the new string using strncpy_s for safe copying
}

// ============================================================================
// MEMBER FUNCTIONS
// ============================================================================

// Return the length of the string, or 0 if the string is nullptr
int stringClass::Stringlen()
{
	if (_str == nullptr)	// Check if _str is a nullptr
		return 0;			// Return 0 if nullptr
	return (int)strlen(_str);	// Else return the length of the string casted as an int
}

// Overload the + operator to concatenate two stringClass objects together with a space between them
stringClass stringClass::operator+(const stringClass& copy)
{
	stringClass temp;		// Temporary stringClass object to hold the result of the concatenation
	int newSize = (int)strlen(_str) + (int)strlen(copy._str) + 2;	// Calculate the new size needed (length of both strings + 1 for space + 1 for null terminator)
	temp._str = new char[newSize];		// Allocate memory for the new string
	strncpy_s(temp._str, newSize, _str, (int)strlen(_str));		// Copy the first string to the new string
	strncat_s(temp._str, newSize, " ", 1);		// Concatenate a space between the two strings
	strncat_s(temp._str, newSize, copy._str, (int)strlen(copy._str));		// Concatenate the second string to the new string
	return temp;		// Return the new stringClass object containing the concatenated string
}

// Overload the + operator to concatenate a stringClass object with a char* string, with a space between them
stringClass stringClass::operator+(const char* copy)
{
	stringClass temp;		// Temporary stringClass object to hold the result of the concatenation
	int newSize = (int)strlen(_str) + (int)strlen(copy) + 2;	// Calculate the new size needed (length of both strings + 1 for space + 1 for null terminator)
	temp._str = new char[newSize];		// Allocate memory for the new string
	strncpy_s(temp._str, newSize, _str, (int)strlen(_str));		// Copy the first string to the new string
	strncat_s(temp._str, newSize, " ", 1);		// Concatenate a space between the two strings
	strncat_s(temp._str, newSize, copy, (int)strlen(copy));		// Concatenate the char* string to the new string
	return temp;		// Return the new stringClass object containing the concatenated string
}

// Overload the = operator to assign one stringClass object to another
// Returns a reference to allow for chaining of assignments (e.g., a = b = c)
stringClass& stringClass::operator=(const stringClass& copy)
{
	if (_str != nullptr)		// Check for nullptr, if not nullptr delete to prevent memory leaks
		delete[] _str;			// Deallocate the existing string

	int newSize = (int)strlen(copy._str) + 1;		// Calculate the new size needed (length of the string in the copy object + 1 for null terminator)
	_str = new char[newSize];		// Allocate memory for the new string
	strncpy_s(_str, newSize, copy._str, strlen(copy._str));		// Copy the string from the copy object to this object's string
	return *this;		// Return a reference to this object
}

// Find and replace a substring in the string with another substring
// Returns a new stringClass object with the modified string
stringClass stringClass::findandreplace(const char* find, const char* replace)
{
	stringClass temp;		// Temporary stringClass object to hold the result of the find and replace operation
	int findLen = (int)strlen(find);		// Length of the substring to find
	int replaceLen = (int)strlen(replace);		// Length of the substring to replace with
	int size = (int)strlen(_str);		// Size of the original string
	int occured = 0;		// Number of occurrences of the substring to find in the original string

	// Count occurrences of the substring to find in the original string
	for (int i = 0; i < size; i++) {
		if (strncmp(&_str[i], find, findLen) == 0) {	// Compare substring starting at index i with the substring to find
			occured++;		// Increment the occurrence count if match is found
		}
	}

	// Calculate new size needed for the modified string
	int objSize = size + (replaceLen - findLen) * occured + 1;		// Original size + difference in lengths * occurrences + 1 for null terminator
	temp._str = new char[objSize];		// Allocate memory for the new string

	// Copy and replace characters
	int tempIndex = 0;		// Index for the new string
	for (int j = 0; j < size; j++) {
		// If the substring at current position matches the substring to find, replace it
		if (strncmp(&_str[j], find, findLen) == 0) {
			strcpy_s(&temp._str[tempIndex], objSize - tempIndex, replace);		// Copy the replace string to the new string
			tempIndex += replaceLen;		// Increment the tempIndex by the length of the replace string
			j += findLen - 1;				// Skip past the found substring in the original string (minus 1 because for loop increments j)
		}
		else {
			temp._str[tempIndex++] = _str[j];		// Copy the current character from the original to the new string
		}
	}
	temp._str[tempIndex] = '\0';		// Null-terminate the new string

	cout << "Number of replacments that occured: " << occured << endl;

	return temp;	// Return the new stringClass object containing the modified string
}

// Remove a substring from the string based on user input for start and end positions
// Returns a new stringClass object with the modified string
stringClass stringClass::removefromString()
{
	stringClass temp;		// Temporary stringClass object to hold the result of the remove operation
	char start[100], end[100];		// Arrays to hold the user input for the start and end of the section to remove
	int size = (int)strlen(_str);		// Size of the original string
	cout << _str << endl;		// Print the original string for reference to the user

	cout << "===Remove Section from string===" << "\nStart: ";
	cin.getline(start, 100);		// Read user input for the start substring
	cin.clear();
	cin.ignore();

	int sizeStart = (int)strlen(start);		// Length of the start substring

	cout << "\nEnd: ";
	cin.getline(end, 100);		// Read user input for the end substring
	cin.clear();
	cin.ignore();
	int sizeEnd = (int)strlen(end);		// Length of the end substring

	int startIndex = 0, endIndex = 0;	// Variables to hold the indices of the start and end of the section to remove

	// Find start and end indices in the original string
	for (int i = 0; i < size; i++) {
		if (strncmp(&_str[i], start, sizeStart) == 0 && startIndex == 0) {
			startIndex = i;		// Store the index where the start substring is found
		}
		if (strncmp(&_str[i], end, sizeEnd) == 0 && endIndex == 0) {
			endIndex = i + sizeEnd;		// Store the index after the end substring is found
		}
	}

	int sizeDiff = endIndex - startIndex;		// Calculate the size of the section to remove
	int tempSize = size - sizeDiff + 1;			// Calculate the new size needed (original size - removed size + 1 for null terminator)

	temp._str = new char[tempSize];			// Allocate memory for the new string
	int tempIndex = 0;		// Index for the new string

	// Copy everything before the start index
	for (int j = 0; j < startIndex; j++) {
		temp._str[tempIndex++] = _str[j];
	}

	// Copy everything after the end index
	for (int j = endIndex; j < size; j++) {
		temp._str[tempIndex++] = _str[j];
	}

	temp._str[tempIndex] = '\0';	// Null-terminate the new string

	return temp;		// Return the new stringClass object containing the modified string
}

// Insert a substring into the string based on user input for the word to insert after
// Returns a new stringClass object with the modified string
stringClass stringClass::insertString(const char* insert)
{
	stringClass temp;		// Temporary stringClass object to hold the result of the insert operation
	int findLen = (int)strlen(insert);		// Length of the substring to insert
	int size = (int)strlen(_str);		// Size of the original string
	int occured = 0;		// Variable to count the number of occurrences of the word to insert after

	char word[20];		// Array to hold the user input for the word to insert after
	int option = 0;		// Variable to hold the user's choice (all occurrences or just the first)
	cout << _str << "\nWhere would you like to insert new word after:" << endl;
	cin.getline(word, 20);		// Read user input for the word to insert after
	cin.clear();
	cin.ignore();

	int replacement = (int)strlen(word);		// Length of the word to insert after

	// Count occurrences of the word to insert after in the original string
	for (int i = 0; i < size; i++) {
		if (strncmp(&_str[i], word, replacement) == 0) {		// Compare substring starting at index i with the word to insert after
			occured++;		// Increment the occurrence count if match is found
		}
	}

	// Prompt the user to choose whether to insert after all occurrences or just the first one
	while (option != 1 && option != 2) {
		cout << "Insert to all or first occurrence: \n1. All\n2. First Occurrence" << endl;
		cin >> option;		// Read user choice
		if (option != 1 && option != 2) {
			cout << "Incorrect input\n" << endl;		// Validate input
		}
	}

	// Calculate the size needed for the modified string
	int objSize;
	if (option == 1)		// All occurrences
		objSize = size + findLen * occured + occured + 1;	// Size + (insert string length * occurrences) + spaces + null terminator
	else		// First occurrence only
		objSize = size + findLen + 2;		// Size + insert string length + space and null terminator

	temp._str = new char[objSize];			// Allocate memory for the new string

	// Insert the substring after the specified word
	int tempIndex = 0;		// Index for the new string
	int insertCount = 0;	// Number of times the insert string was inserted

	for (int j = 0; j < size; j++) {
		// If the substring at current position matches the word to insert after
		if (strncmp(&_str[j], word, replacement) == 0 && (option == 1 || insertCount == 0)) {
			strcpy_s(&temp._str[tempIndex], objSize - tempIndex, word);		// Copy the word to insert after to the new string
			tempIndex += replacement;		// Increment the index past the word
			strncat_s(&temp._str[tempIndex], objSize - tempIndex, " ", 1);	// Concatenate a space after the word
			tempIndex += 1;		// Increment the index past the space
			strcpy_s(&temp._str[tempIndex], objSize - tempIndex, insert);	// Copy the substring to insert to the new string
			tempIndex += findLen;		// Increment the index past the inserted substring
			j += replacement - 1;		// Skip past the word in the original string (minus 1 because for loop increments j)
			insertCount++;		// Increment the insert count
		}
		else {
			temp._str[tempIndex++] = _str[j];	// Copy the current character from the original to the new string
		}
	}
	temp._str[tempIndex] = '\0';		// Null-terminate the new string

	cout << "Original: " << _str << endl;
	cout << "Result: " << temp._str << endl;

	return temp;	// Return the new stringClass object containing the modified string
}

// Sort the words in the string alphabetically and return a new stringClass object with the sorted string
stringClass stringClass::sortable(const stringClass& other)
{
	stringClass temp;		// Temporary stringClass object to hold the result of the sort operation

	char* context = nullptr;		// Context pointer for strtok_s
	char copy[500];		// Array to hold a copy of the original string (strtok_s modifies the string)

	strcpy_s(copy, 500, _str);		// Copy the original string to the copy array
	char* token[100];		// Array to hold pointers to the tokens (words)
	int tokenNum = 0;		// Counter for the number of tokens

	// Tokenize the string by splitting on spaces
	char* nextToken = strtok_s(copy, " ", &context);
	while (nextToken != nullptr && tokenNum < 100) {		// Loop until no more tokens or max tokens reached
		token[tokenNum] = new char[strlen(nextToken) + 1];		// Allocate memory for the token
		strcpy_s(token[tokenNum], strlen(nextToken) + 1, nextToken);		// Copy the token to the array
		tokenNum++;		// Increment the token counter
		nextToken = strtok_s(nullptr, " ", &context);		// Get the next token
	}

	// Sort the tokens alphabetically using the std::sort algorithm
	sort(token, token + tokenNum, [](const char* a, const char* b){return strcmp(a, b) < 0;});

	// Build the sorted string
	int size = (int)strlen(_str) + 1;		// Calculate the size needed for the sorted string
	temp._str = new char[size];		// Allocate memory for the sorted string
	temp._str[0] = '\0';		// Initialize the string to empty (null-terminate at the beginning)

	// Concatenate the sorted tokens with spaces between them
	for (int i = 0; i < tokenNum; i++)
	{
		strncat_s(temp._str, size, token[i], (int)strlen(token[i]));		// Concatenate the token to the sorted string
		if (i < tokenNum - 1)		// If not the last token
			strncat_s(temp._str, size, " ", 1);		// Add a space after the token
		delete[] token[i];		// Deallocate the token to prevent memory leaks
	}

	return temp;		// Return the new stringClass object containing the sorted string
}

// ============================================================================
// GLOBAL OPERATOR FUNCTIONS
// ============================================================================

// Overload the + operator to concatenate a char* string with a stringClass object, with a space between them
stringClass operator+(const char* word, const stringClass& copy)
{
	stringClass temp;		// Temporary stringClass object to hold the result of the concatenation
	int newSize = (int)strlen(copy._str) + (int)strlen(word) + 2;		// Calculate the new size needed (length of both strings + 1 for space + 1 for null terminator)
	temp._str = new char[newSize];		// Allocate memory for the new string
	strncpy_s(temp._str, newSize, word, strlen(word));		// Copy the char* string to the new string
	strncat_s(temp._str, newSize, " ", 1);		// Concatenate a space between the two strings
	strncat_s(temp._str, newSize, copy._str, strlen(copy._str));		// Concatenate the stringClass object's string to the new string
	return temp;		// Return the new stringClass object containing the concatenated string
}

// Overload the >> operator to read a single word from input and assign it to a stringClass object
istream& operator>>(istream& in, stringClass& obj)
{
	char input[100];		// Array to hold the input string
	in >> input;		// Read a single word from the input stream

	if (obj._str != nullptr)		// Check if the stringClass object already has a string allocated
		delete[] obj._str;		// Deallocate the existing string to prevent memory leaks

	int size = (int)strlen(input) + 1;		// Calculate the size needed for the input string
	obj._str = new char[size];		// Allocate memory for the new string
	strncpy_s(obj._str, size, input, strlen(input));		// Copy the input string to the stringClass object
	return in;		// Return the input stream to allow for chaining
}

// Overload the << operator to output the string of a stringClass object to the output stream
ostream& operator<<(ostream& out, const stringClass& obj)
{
	out << obj._str;		// Output the string to the output stream
	return out;		// Return the output stream to allow for chaining
}

// Overload the == operator to compare two stringClass objects word by word
bool operator==(const stringClass& obj1, const stringClass& obj2)
{
	char object1[100];		// Array to hold a copy of the first stringClass object's string
	char object2[100];		// Array to hold a copy of the second stringClass object's string
	char* context1 = nullptr;		// Context pointer for strtok_s for the first string
	char* context2 = nullptr;		// Context pointer for strtok_s for the second string

	strcpy_s(object1, 100, obj1._str);		// Copy the first stringClass object's string to the array
	strcpy_s(object2, 100, obj2._str);		// Copy the second stringClass object's string to the array

	char* token1 = strtok_s(object1, " ", &context1);		// Get the first token (word) from the first string
	char* token2 = strtok_s(object2, " ", &context2);		// Get the first token (word) from the second string

	int diff = 0;		// Counter for the number of differences found
	int wordIndex = 0;		// Counter for the current word index being compared

	cout << "\nstringClass 1: " << obj1._str << endl;
	cout << "stringClass 2: " << obj2._str << endl;

	// Compare the tokens (words) from both strings
	while (token1 != nullptr || token2 != nullptr) {
		wordIndex++;		// Increment the word index
		// Check if one token is missing or if the tokens are different
		if (token1 == nullptr || token2 == nullptr || (strcmp(token1, token2) != 0)) {
			cout << "Word " << wordIndex << ": " << (token1 ? token1 : "missing")
				<< " vs " << (token2 ? token2 : "missing") << " - DIFFERENT" << endl;
			diff++;		// Increment the difference counter
		}
		else {
			cout << "Word " << wordIndex << ": " << token1 << " - SAME" << endl;
		}

		token1 = (token1 != nullptr) ? strtok_s(nullptr, " ", &context1) : nullptr;		// Get the next token from the first string
		token2 = (token2 != nullptr) ? strtok_s(nullptr, " ", &context2) : nullptr;		// Get the next token from the second string
	}

	cout << "Total words compared: " << wordIndex << endl;
	cout << "Total differences: " << diff << endl;

	return (strcmp(obj1._str, obj2._str) == 0);		// Return true if the strings are equal, false otherwise
}