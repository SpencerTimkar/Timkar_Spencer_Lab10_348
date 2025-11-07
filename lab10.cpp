// EECS 348 Lab 10 String Calculator
// Spencer Timkar 
// 3177801
// https://www.w3schools.com/cpp/cpp_ref_string.asp This was very helpful for string operations
// Overall w3schools helped me a lot with the different libraries as well
// Chat GPT created a test file for me and helped with debugging


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <algorithm>

using namespace std;

bool isAllZeros(const string &tempString) { //Checks if a string is all 0s
    for (char c : tempString) { //Iterates through the characters of the string
        if (c != '0') return false; // if any of them are !0, return false
    }

    return true; //Otherwise return true
}

void stripLeadingZeros(string &s) { //Remove the leading 0s
    size_t i = 0; //Initialize the iterator
    while (i + 1 < s.size() && s[i] == '0') i++; //While i is 1 less than size and the current value isn't 0
    if (i > 0) s.erase(0, i); //Erase the 0 at that spot
}

void stripTrailingZeros(string &tempString) { //Remove the 0's at the end
    while (!tempString.empty() && tempString.back() == '0') { //While the string isn't empty and the last value is 0
        tempString.pop_back(); //remove it
    }
}


bool isValidDouble(const string &text){ //Check if the double is valid
    if (text.empty()) return false; //If it's empty, return false

    size_t i = 0; //universal iterator for this function (dope)

    if (text[i] == '+' || text[i] == '-') i++; //Skip the sign


    int digitsBefore = 0; //initialize the digts before var
    while (i < text.size() && isdigit(static_cast<unsigned char>(text[i]))) { //While i is less than the size
        digitsBefore++; //And the value is a digit
        i++; //iterate i and digitsbefore
    }
    if (digitsBefore == 0) { //check if there are digits before the decimal
        return false; //if not, return false
    }

    int digitsAfter = 0; //Init digits after. var
    if (i < text.size() && text[i] == '.') { //If i is in range and the valure is a .
        i++; // Go past decimal point
        while (i < text.size() && isdigit(static_cast<unsigned char>(text[i]))) { //While i is in range and the value is a digit
            digitsAfter++; //Iterate digits after
            i++; //and i
        }
        if (digitsAfter == 0) return false; // If decimal point exists, must have digits after it
    }

    if (!(i == text.size())) {
        return false;
    }
    return true;
}

struct ParsedDouble
{
    int sign;     // +1 or -1
    string intPart;  // integer digits
    string fracPart;  // digits
};

ParsedDouble parseString(const string &text) //parse string function
{
    ParsedDouble parsed; //initialize the struct
    size_t i = 0; //initialize i

    if (text[i] == '-') { parsed.sign = -1; i++; } // if first char is '-', set sign and advance
    else if (text[i] == '+') { parsed.sign = +1; i++; } // if first char is '+', set sign and advance
    else { parsed.sign = +1; } // no explicit sign, do not advance

    size_t pos = text.find('.', i); //look for the .
    if (pos == string::npos) { //If there isn't one
        parsed.intPart = text.substr(i); //Then the whole thing is the int part
        parsed.fracPart = ""; //and the frac part is empty
    } else {
        parsed.intPart = text.substr(i, pos - i); //otherwise split it into the int part
        parsed.fracPart = text.substr(pos + 1); //and the fractional path
    }

    stripLeadingZeros(parsed.intPart); //strip leading 0's for the int part
    if (parsed.intPart.empty()) parsed.intPart = "0"; //If the int part is empty, ensure that it has at least one 0

    return parsed; //return the parsed struct
}

int cmpBigInt(const string &a, const string &b) { //Compare big int function
    if (a.size() != b.size()) { //If the sizes are different
    return (a.size() < b.size()) ? -1 : 1; //compare them with the TERNARY guy (love that)
    }
    if (a == b) return 0; //If they are the same, return 0
    return (a < b) ? -1 : 1; //lexicographic comparison works MAGICALLy
}

string addBigInt(const string &a, const string &b) { //grade-school addition method (had to google this tbh)
    string result; //store the final result
    int firstStringIndex = static_cast<int>(a.size()) - 1; //start at rightmost digit of first string
    int secondStringIndex = static_cast<int>(b.size()) - 1; //start at rightmost digit of second string
    int carryOver = 0; //track carry from previous column

    while (firstStringIndex >= 0 || secondStringIndex >= 0 || carryOver) { //continue while digits remain or carry exists
        int firstDigit = 0; //initialize first digit
        if (firstStringIndex >= 0) { //if first string has digits left
            firstDigit = a[firstStringIndex] - '0'; //convert char to int
        }
        
        int secondDigit = 0; //initialize second digit
        if (secondStringIndex >= 0) { //if second string has digits left
            secondDigit = b[secondStringIndex] - '0'; //convert char to int
        }
        
        int digitSum = firstDigit + secondDigit + carryOver; //add digits and carry
        result.push_back(char('0' + (digitSum % 10))); //store ones digit as char
        carryOver = digitSum / 10; //calculate new carry
        firstStringIndex--; secondStringIndex--; //move to next position left
    }

    reverse(result.begin(), result.end()); //reverse because we built backwards
    return result; //return the final sum
}

string subBigIntNonNeg(const string &A, const string &B) { //Subtract big integers (A-B where A>=B)
    string res; //Store the result
    int i = static_cast<int>(A.size()) - 1; //Start at rightmost digit of A
    int j = static_cast<int>(B.size()) - 1; //Start at rightmost digit of B
    int borrow = 0; //Track borrow from previous column

    while (i >= 0) { //Continue while A has digits
        int da = (A[i] - '0') - borrow; //Get digit from A and subtract borrow
        int db = (j >= 0) ? (B[j] - '0') : 0; //Get digit from B (or 0 if B exhausted)
        if (da < db) { da += 10; borrow = 1; } //If we need to borrow, add 10 and set borrow
        else { borrow = 0; } //Otherwise no borrow needed
        int d = da - db; //Calculate the difference
        res.push_back(char('0' + d)); //Add the digit to result
        i--; j--; //Move to next position left
    }

    while (res.size() > 1 && res.back() == '0') res.pop_back(); //Remove leading zeros but keep at least one digit
    reverse(res.begin(), res.end()); //Reverse because we built backwards
    return res; //Return the result
}

string addStringsAsDoubles(const string &left, const string &right) { //Main addition function for double strings
    if (!isValidDouble(left) || !isValidDouble(right)) { //Check if both strings are valid doubles
        return "INVALID"; //Return invalid if either is bad
    }

    ParsedDouble A = parseString(left); //Parse the left string into components
    ParsedDouble B = parseString(right); //Parse the right string into components

    size_t length = max(A.fracPart.size(), B.fracPart.size()); //Get the max fractional length needed
    
    string fracA = A.fracPart, fracB = B.fracPart; //Copy the fractional parts
    
    fracA.append(length - fracA.size(), '0'); //Pad fracA with zeros to match length
    fracB.append(length - fracB.size(), '0'); //Pad fracB with zeros to match length

    string bigA = A.intPart + fracA; //Combine int and frac parts for A (removes decimal)
    string bigB = B.intPart + fracB; //Combine int and frac parts for B (removes decimal)

    int outSign = +1; //Initialize the output sign
    string mag; //Initialize the magnitude string

    if (A.sign == B.sign) { //if the signs are the same
        mag = addBigInt(bigA, bigB); //add magnitudes
        outSign = A.sign;            //sign preserved (unless zero)
    } else { //if the signs are different you gotta think about it
        int cmp = cmpBigInt(bigA, bigB); //Compare the magnitudes to see which is bigger
        if (cmp == 0) { //if they are the same magnitude
            mag = "0";              //exact cancel = zero
            outSign = +1; //Zero is always positive
        } else if (cmp > 0) { //If A's magnitude is bigger
            mag = subBigIntNonNeg(bigA, bigB); //Subtract B from A
            outSign = A.sign;       //A is bigger keep A's sign
        } else { //If B's magnitude is bigger
            mag = subBigIntNonNeg(bigB, bigA); //Subtract A from B
            outSign = B.sign;       //B is bigger -> keep B's sign
        }
    }

    if (isAllZeros(mag)) { //If the result is all zeros
        return "0"; //Just return simple zero
    }

    if (mag.size() <= length) { //Check if we need padding to place decimal correctly
        string pad(length + 1 - mag.size(), '0'); //Create the needed padding zeros
        mag = pad + mag; //Add padding to the front
    }

    string intPart = mag.substr(0, mag.size() - length); //Split back into integer part
    string fracPart = mag.substr(mag.size() - length); //and fractional part

    stripLeadingZeros(intPart); //Get rid of the leading 0's from the int part
    if (intPart.empty()) intPart = "0"; // ensure at least one digit remains (safety)
    stripTrailingZeros(fracPart); //get rid of the trailing 0's from the fractional part

    string out; //Define the output string
    if (outSign < 0) out.push_back('-'); //Add the negative sign if needed

    if (fracPart.empty()) { //If the fractional part is empty (no decimal needed)
        out += intPart; //Just add the integer part
    } else { //otherwise we need the decimal point
        out += intPart; //Add the integer part
        out.push_back('.'); //Add the decimal point
        out += fracPart; //Add the fractional part
    }

    return out; //return the final result
}

bool isEmptyLine(const string &line) { //Check if a line is empty or only whitespace
    for (char c : line) { //Iterate through each character
        if (!isspace(static_cast<unsigned char>(c))) { //If any character is not whitespace
            return false; //Return false
        }
    }
    return true; //If all characters are whitespace, return true
}

string getFilePath() { //Get filepath function
    string filePath = ""; //Filepath string

    do { //Do while loop
        cout << "Enter file path: "; //promp
        cin >> filePath; //get input
    }   while (!ifstream(filePath).good()); //check if its good, if not do it again

    return filePath; //return it
}


int main() { //Main function - the heart of the program
    string fileName = getFilePath(); //get file path from user input
    
    ifstream fin(fileName); //open the input file for reading

    string line; //String to hold each line we read
    int lineNumber = 0; //track the line number for clearer error messages

    while (getline(fin, line)) //read each line from the file
    {
        lineNumber++; //increment line number for tracking

        if (isEmptyLine(line)) continue; //skip empty lines (no point processing them)

        string a, b; //Create 2 vars for storing the two numbers from each line
        {
            istringstream iss(line); // Create a string stream from the line
            iss >> a >> b; //Split the line into a and b based on whitespace
        }

        if (a.empty() || b.empty()) //if we don't have exactly two tokens
        {
            cout << "Line " << lineNumber << ": invalid format\n"; //print error message
            continue; //move to next line (skip this one)
        }

        string result = addStringsAsDoubles(a, b); //perform the actual addition

        if (result == "INVALID") { //If either input was invalid
            bool validA = isValidDouble(a); //Check which one(s) are invalid
            bool validB = isValidDouble(b); //So we can give specific error messages
            if (!validA && !validB) { //Both are bad
                cout << "Line " << lineNumber << ": both numbers are invalid: \"" << a << "\" and \"" << b << "\"\n";
            } else if (!validA) { //Just A is bad
                cout << "Line " << lineNumber << ": invalid number: \"" << a << "\"\n";
            } else { //Just B is bad
                cout << "Line " << lineNumber << ": invalid number: \"" << b << "\"\n";
            }
            continue; //go to next line (skip this one)
        }

        cout << result << "\n"; //print the successful result
    }

    return 0; //return 0 -- success
}