/*
 * Title: Lab 3 - Evaluator
 * Purpose: Evaluates postfix expressions using a stack
 * Author: Sangam Prajapati
 * Date: May 13, 2025
 */

#include "evaluator.h"

#include <string>
#include <stack>
#include <vector>
#include <cmath>

using namespace std;

/**
 * Helper function definations
 */
double Calculate(double n1, double n2, char operation);		// Performs arithmetic operation between two numbers
bool IsValidNumber(string& token); 							// Checks whether the given token is valid number or not


/**
 * Evaluate function
 * Evaluates a postfix expression passed as a string and returns the result of the expression
 * @param postfix string representing the postfix expression to evaluate
 * @param error reference to a boolean, sets true if an error occurs, otherwise sets to false
 * @return result of evaluating the postfix expression, or -1 if invalid expression or error occurs
 */
double Evaluate(const string& postfix, bool& error){

	if (postfix.length() == 0) {							// Checks if the input string is empty
		error = true;
		return -1;
	}

	stack<double> stack;									// Stack to store numbers
    vector<string> token;									// Vector to store tokens after spliting the string with ' '
    string currentToken;
    for (size_t i = 0; i < postfix.length(); i++) {
    	char current = postfix.at(i);
      	if (current == ' ') {
        	if (!currentToken.empty()) {
            	token.push_back(currentToken);				// Adds token to the vecotr if the currentToken is not empty and the current char is ' '
                currentToken.clear();						// Clears all the char in currentToken
            }
        } else {
          currentToken += current;							// Concnates current char to the currentToken until the char is ' '
        }
    }
	if (!currentToken.empty()) {							// Adds the last token to the vector if the string doesnot end with ' '
		token.push_back(currentToken);
    }

	for (size_t i = 0; i < token.size(); i++) {
     	if (IsValidNumber(token[i])) {																	// Checks if the token is valid number or not using a helper function IsValidNumber
        	stack.push(stod(token[i]));																	// Adds the token to the stack after converting the string to decimal using stod
        } else if (token[i].length() == 1 && (token[i][0] == '+' || token[i][0] == '-' ||				// Checks if the token is an operator and also size of the string is 1.
          token[i][0] == '*' || token[i][0] == '/' || token[i][0] == '^') && stack.size() >= 2) {    	// Also makes sure there are at least 2 numbers in the stack
			double operand2 = stack.top(); stack.pop();													// Using stack FIFO, so first top is the operand2
            double operand1 = stack.top(); stack.pop();													// Second top is the operand1

            if (token[i][0] == '/' && operand2 == 0) {													// Handel devision by zero error
              error = true;
              return -1;
            }

			stack.push(Calculate(operand1, operand2, token[i][0]));										// Calculates the operation and push result back to stack
        } else {
       		error = true;
            return -1;
        }
    }
	if (stack.size() != 1) { 																			// Checks if the stack is more than 1 or stacke is empty
    	error = true;
        return -1;
    }
    error = false;
    return stack.top();
}


/**
 * Calculate function
 * Helper function to perform given arithmetic operation on two numbers
 * @param n1 operand 1
 * @param n2 operand 2
 * @param operation operation to perform
 * @result returns the result of the arithmetic operation
 */
double Calculate(double n1, double n2, char operation) {
	if (operation == '+') {									// Calculates addition
		return n1 + n2;
	} else if (operation == '-') {							// Calculates substraction
		return n1 - n2;
	} else if (operation == '*') {							// Calculates multiplication
		return n1 * n2;
	} else if (operation == '/') {							// Calculates division
        return n1 / n2;
	} else if (operation == '^') {							// Calculates exponent
		return pow(n1, n2);
	} else {
		return -1;											// Returns -1 if invalid operation
    }
}


/**
 * IsValidNumber function
 * Helper function to check if the toke is a valid number or not
 * @param token token to check if it's a valid number
 * @result returns true if the token is a valid number, false otherwise
 */
bool IsValidNumber(string& token) {
	for (size_t i = 0; i < token.length(); i++) {
		char test = token[i];
		if (!(test == '0' || test == '1' || test == '2' || test == '3' || test == '4' ||
			  test == '5' || test == '6' || test == '7' || test == '8' || test == '9' || test == '.')) {
			return false;
			}
	}
	return true;
}
