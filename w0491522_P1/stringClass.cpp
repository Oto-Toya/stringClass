#include "stringClass.h"

// ============================================================================
// CONSTRUCTORS AND DESTRUCTORS
// ============================================================================

stringClass::stringClass()
{
	cout << "Default constructor called - pointer set to null" << endl;
	_str = nullptr;
}

stringClass::stringClass(const char* word)
{
	cout << "Constructor with char* parameter called - pointer set to char*" << endl;
	_str = new char[strlen(word) + 1];
	strncpy_s(_str, (strlen(word) + 1), word, strlen(word));
}

stringClass::~stringClass()
{
	cout << "Destructor called - pointer deleted" << endl;
	delete[] _str;
}

stringClass::stringClass(stringClass& copy)
{
	cout << "Copy construtor called - pointer set to char*" << endl;
	_str = new char[strlen(copy._str) + 1];
	strncpy_s(_str, (strlen(copy._str) + 1), copy._str, strlen(copy._str));
}

// ============================================================================
// MEMBER FUNCTIONS
// ============================================================================

int stringClass::Stringlen()
{
	if (_str == nullptr)
		return 0;
	return (int)strlen(_str);
}

stringClass stringClass::operator+(stringClass& copy)
{
	stringClass temp;
	int newSize = (int)strlen(_str) + (int)strlen(copy._str) + 2;
	temp._str = new char[newSize];
	strncpy_s(temp._str, newSize, _str, (int)strlen(_str));
	strncat_s(temp._str, newSize, " ", 1);
	strncat_s(temp._str, newSize, copy._str, (int)strlen(copy._str));
	return temp;
}

stringClass stringClass::operator+(const char* copy)
{
	stringClass temp;
	int newSize = (int)strlen(_str) + (int)strlen(copy) + 2;
	temp._str = new char[newSize];
	strncpy_s(temp._str, newSize, _str, (int)strlen(_str));
	strncat_s(temp._str, newSize, " ", 1);
	strncat_s(temp._str, newSize, copy, (int)strlen(copy));
	return temp;
}

stringClass& stringClass::operator=(stringClass& copy)
{
	if (_str != nullptr)
		delete[] _str;

	int newSize = (int)strlen(copy._str) + 1;
	_str = new char[newSize];
	strncpy_s(_str, newSize, copy._str, strlen(copy._str));
	return *this;
}

stringClass stringClass::findandreplace(const char* find, const char* replace)
{
	stringClass temp;
	int findLen = (int)strlen(find);
	int replaceLen = (int)strlen(replace);
	int size = (int)strlen(_str);

	// Count occurrences
	int occured = 0;
	for (int i = 0; i < size; i++) {
		if (strncmp(&_str[i], find, findLen) == 0) {
			occured++;
		}
	}

	// Calculate new size
	int objSize = size + (replaceLen - findLen) * occured + 1;
	temp._str = new char[objSize];

	// Copy and replace
	int tempIndex = 0;
	for (int j = 0; j < size; j++) {
		if (strncmp(&_str[j], find, findLen) == 0) {
			strcpy_s(&temp._str[tempIndex], objSize - tempIndex, replace);
			tempIndex += replaceLen;
			j += findLen - 1;
		}
		else {
			temp._str[tempIndex++] = _str[j];
		}
	}
	temp._str[tempIndex] = '\0';

	cout << "Number of replacments that occured: " << occured << endl;

	return temp;
}

stringClass stringClass::removefromString()
{
	stringClass temp;
	char start[100], end[100];
	int size = (int)strlen(this->_str);
	cout << this->_str << endl;

	cout << "===Remove Section from string===" << "\nStart: ";
	cin.getline(start, 100);
	cin.clear();
	cin.ignore();

	int sizeStart = (int)strlen(start);

	cout << "\nEnd: ";
	cin.getline(end, 100);
	cin.clear();
	cin.ignore();
	int sizeEnd = (int)strlen(end);

	int startIndex = 0, endIndex = 0;

	// Find start and end indices
	for (int i = 0; i < size; i++) {
		if (strncmp(&this->_str[i], start, sizeStart) == 0 && startIndex == 0) {
			startIndex = i;
		}
		if (strncmp(&this->_str[i], end, sizeEnd) == 0 && endIndex == 0) {
			endIndex = i + sizeEnd;
		}
	}

	int sizeDiff = endIndex - startIndex;
	int tempSize = size - sizeDiff + 1;

	temp._str = new char[tempSize];
	int tempIndex = 0;

	// Copy before start
	for (int j = 0; j < startIndex; j++) {
		temp._str[tempIndex++] = this->_str[j];
	}

	// Copy after end
	for (int j = endIndex; j < size; j++) {
		temp._str[tempIndex++] = this->_str[j];
	}

	temp._str[tempIndex] = '\0';

	return temp;
}

stringClass stringClass::insertString(const char* insert)
{
	stringClass temp;
	int findLen = (int)strlen(insert);
	int size = (int)strlen(this->_str);
	int occured = 0;

	char word[20];
	int option = 0;
	cout << this->_str << "\nWhere would you like to insert new word after:" << endl;
	cin.getline(word, 20);
	cin.clear();
	cin.ignore();

	int replacement = (int)strlen(word);

	// Count occurrences
	for (int i = 0; i < size; i++) {
		if (strncmp(&_str[i], word, replacement) == 0) {
			occured++;
		}
	}

	// Get insertion option
	while (option != 1 && option != 2) {
		cout << "Insert to all or first occurrence: \n1. All\n2. First Occurrence" << endl;
		cin >> option;
		if (option != 1 && option != 2) {
			cout << "Incorrect input\n" << endl;
		}
	}

	// Calculate size
	int objSize;
	if (option == 1)
		objSize = size + findLen * occured + occured + 1;
	else
		objSize = size + findLen + 2;

	temp._str = new char[objSize];

	// Insert string
	int tempIndex = 0;
	int insertCount = 0;
	for (int j = 0; j < size; j++) {
		if (strncmp(&_str[j], word, replacement) == 0 && (option == 1 || insertCount == 0)) {
			strcpy_s(&temp._str[tempIndex], objSize - tempIndex, word);
			tempIndex += replacement;
			strncat_s(&temp._str[tempIndex], objSize - tempIndex, " ", 1);
			tempIndex += 1;
			strcpy_s(&temp._str[tempIndex], objSize - tempIndex, insert);
			tempIndex += findLen;
			j += replacement - 1;
			insertCount++;
		}
		else {
			temp._str[tempIndex++] = _str[j];
		}
	}
	temp._str[tempIndex] = '\0';

	cout << "Original: " << this->_str << endl;
	cout << "Result: " << temp._str << endl;

	return temp;
}

stringClass stringClass::sortable(stringClass&)
{
	stringClass temp;
	
	char* context = nullptr;
	char copy[500];
	
	strcpy_s(copy, 500, this->_str);
	char* token[100];
	int tokenNum = 0;

	char* nextToken = strtok_s(copy, " ", &context);
	while (nextToken != nullptr && tokenNum < 100) {
		token[tokenNum] = new char[strlen(nextToken) + 1];
		strcpy_s(token[tokenNum], strlen(nextToken) + 1, nextToken);
		tokenNum++;
		nextToken = strtok_s(nullptr, " ", &context);
	}

	sort(token, token + tokenNum, [](const char* a, const char* b){return strcmp(a, b) < 0;});
	
	int size = (int)strlen(this->_str) + 1;
	temp._str = new char[size];
	temp._str[0] = '\0';
	
	for (int i = 0; i < tokenNum; i++)
	{
		strncat_s(temp._str, size, token[i], (int)strlen(token[i]));
		if (i < tokenNum - 1) 
			strncat_s(temp._str, size, " ", 1);
		delete[] token[i];
	}

	return temp;
}

// ============================================================================
// GLOBAL OPERATOR FUNCTIONS
// ============================================================================

stringClass operator+(const char* word, stringClass& copy)
{
	stringClass temp;
	int newSize = (int)strlen(copy._str) + (int)strlen(word) + 2;
	temp._str = new char[newSize];
	strncpy_s(temp._str, newSize, word, strlen(word));
	strncat_s(temp._str, newSize, " ", 1);
	strncat_s(temp._str, newSize, copy._str, strlen(copy._str));
	return temp;
}

istream& operator>>(istream& in, stringClass& obj)
{
	char input[100];
	in >> input;

	if (obj._str != nullptr)
		delete[] obj._str;

	int size = (int)strlen(input) + 1;
	obj._str = new char[size];
	strncpy_s(obj._str, size, input, strlen(input));
	return in;
}

ostream& operator<<(ostream& out, stringClass& obj)
{
	out << obj._str;
	return out;
}

bool operator==(stringClass& obj1, stringClass& obj2)
{
	char object1[100];
	char object2[100];
	char* context1 = nullptr;
	char* context2 = nullptr;

	strcpy_s(object1, 100, obj1._str);
	strcpy_s(object2, 100, obj2._str);

	char* token1 = strtok_s(object1, " ", &context1);
	char* token2 = strtok_s(object2, " ", &context2);

	int diff = 0;
	int wordIndex = 0;

	cout << "\nstringClass 1: " << obj1._str << endl;
	cout << "stringClass 2: " << obj2._str << endl;

	while (token1 != nullptr || token2 != nullptr) {
		wordIndex++;
		if (token1 == nullptr || token2 == nullptr || (strcmp(token1, token2) != 0)) {
			cout << "Word " << wordIndex << ": " << (token1 ? token1 : "missing")
				<< " vs " << (token2 ? token2 : "missing") << " - DIFFERENT" << endl;
			diff++;
		}
		else {
			cout << "Word " << wordIndex << ": " << token1 << " - SAME" << endl;
		}

		token1 = (token1 != nullptr) ? strtok_s(nullptr, " ", &context1) : nullptr;
		token2 = (token2 != nullptr) ? strtok_s(nullptr, " ", &context2) : nullptr;
	}

	cout << "Total words compared: " << wordIndex << endl;
	cout << "Total differences: " << diff << endl;

	return (strcmp(obj1._str, obj2._str) == 0);
}