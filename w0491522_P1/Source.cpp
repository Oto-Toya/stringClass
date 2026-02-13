#include <iostream>
#include "stringClass.h"
using namespace std;

int main()
{
	cout << "============================================" << endl;
	cout << "  STRING CLASS TESTING PROGRAM" << endl;
	cout << "============================================\n" << endl;

	// ========== TEST 1: Constructors ==========
	cout << "TEST 1: CONSTRUCTORS" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str1;                          // Default constructor
	stringClass str2("Hello World");           // Constructor with char*
	stringClass str3 = str2;                   // Copy constructor
	cout << "\n";

	// ========== TEST 2: Stringlen() ==========
	cout << "TEST 2: STRINGLEN()" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "str1 length: " << str1.Stringlen() << endl;
	cout << "str2 length: " << str2.Stringlen() << endl;
	cout << "str2 = \"" << str2 << "\"" << endl;
	cout << "\n";

	// ========== TEST 3: operator+ (stringClass + stringClass) ==========
	cout << "TEST 3: OPERATOR+ (stringClass + stringClass)" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str4("Hello");
	stringClass str5("World");
	stringClass str6 = str4 + str5;
	cout << "str4 = \"" << str4 << "\"" << endl;
	cout << "str5 = \"" << str5 << "\"" << endl;
	cout << "str6 = str4 + str5 = \"" << str6 << "\"" << endl;
	cout << "\n";

	// ========== TEST 4: operator+ (stringClass + char*) ==========
	cout << "TEST 4: OPERATOR+ (stringClass + char*)" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str7("Programming");
	stringClass str8 = str7 + "Language";
	cout << "str7 = \"" << str7 << "\"" << endl;
	cout << "str8 = str7 + \"Language\" = \"" << str8 << "\"" << endl;
	cout << "\n";

	// ========== TEST 5: operator+ (char* + stringClass) ==========
	cout << "TEST 5: OPERATOR+ (char* + stringClass)" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str9("Plus");
	stringClass str10 = "C" + str9;
	cout << "str9 = \"" << str9 << "\"" << endl;
	cout << "str10 = \"C\" + str9 = \"" << str10 << "\"" << endl;
	cout << "\n";

	// ========== TEST 6: operator= ==========
	cout << "TEST 6: OPERATOR=" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str11("Source");
	stringClass str12;
	str12 = str11;
	cout << "str11 = \"" << str11 << "\"" << endl;
	cout << "str12 = str11 = \"" << str12 << "\"" << endl;
	cout << "\n";

	// ========== TEST 7: findandreplace() ==========
	cout << "TEST 7: FINDANDREPLACE()" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str13("The quick brown fox jumps over the lazy dog");
	cout << "Original: \"" << str13 << "\"" << endl;
	stringClass str14 = str13.findandreplace("the", "THE");
	cout << "Result after replacing 'the' with 'THE':" << endl;
	cout << "\"" << str14 << "\"" << endl;
	cout << "\n";

	// ========== TEST 8: removefromString() ==========
	cout << "TEST 8: REMOVEFROMSTRING()" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str15("apple banana cherry date elderberry fig grape");
	cout << "Original: \"" << str15 << "\"" << endl;
	stringClass str16 = str15.removefromString();
	cout << "Result: \"" << str16 << "\"" << endl;
	cout << "\n";

	// ========== TEST 9: insertString() ==========
	cout << "TEST 9: INSERTSTRING()" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str17("I love programming");
	cout << "Original: \"" << str17 << "\"" << endl;
	stringClass str18 = str17.insertString("really");
	cout << "\n";

	// ========== TEST 10: operator>> ==========
	cout << "TEST 10: OPERATOR>> (Input)" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str19;
	cout << "Enter a single word to test input: ";
	cin >> str19;
	cout << "You entered: \"" << str19 << "\"" << endl;
	cout << "\n";

	// ========== TEST 11: operator<< ==========
	cout << "TEST 11: OPERATOR<< (Output)" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str20("Direct Output Test");
	cout << "Output using operator<<: ";
	cout << str20 << endl;
	cout << "\n";

	// ========== TEST 12: operator== ==========
	cout << "TEST 12: OPERATOR== (Comparison)" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str21("hello world test");
	stringClass str22("hello different test");
	cout << "Comparing strings:" << endl;
	if (str21 == str22) {
		cout << "Strings are equal" << endl;
	}
	else {
		cout << "Strings are different" << endl;
	}
	cout << "\n";

	// ========== TEST 13: Copy Constructor ==========
	cout << "TEST 13: COPY CONSTRUCTOR" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str23("Original String");
	stringClass str24 = str23;
	cout << "str23 = \"" << str23 << "\"" << endl;
	cout << "str24 = str23 (copy) = \"" << str24 << "\"" << endl;
	cout << "\n";

	// ============ TEST 14: Sort ============
	cout << "TEST 14: SORTABLE()" << endl;
	cout << "-------------------------------------------" << endl;
	stringClass str25("banana apple cherry");
	stringClass str26 = str25.sortable(str25);
	cout << "Original: \"" << str25 << "\"" << endl;
	cout << "Sorted: \"" << str26 << "\"" << endl;

	cout << "============================================" << endl;
	cout << "  ALL TESTS COMPLETED SUCCESSFULLY!" << endl;
	cout << "============================================" << endl;

	return 0;
}