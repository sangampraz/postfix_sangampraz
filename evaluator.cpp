#include "evaluator.h"

#include <string>
#include <stack>
#include <vector>
#include <cmath>

using namespace std;

double Calculate(double n1, double n2, char operation);
bool IsValidNumber(string& token);


double Evaluate(const string& postfix, bool& error){

	if (postfix.length() == 0) {
		error = true;
		return -1;
	}

	stack<double> stack;
    vector<string> token;
    string currentToken;
    for (size_t i = 0; i < postfix.length(); i++) {
    	char current = postfix.at(i);
      	if (current == ' ') {
        	if (!currentToken.empty()) {
            	token.push_back(currentToken);
                currentToken.clear();
            }
        } else {
          currentToken += current;
        }
    }
	if (!currentToken.empty()) {
		token.push_back(currentToken);
    }

	for (size_t i = 0; i < token.size(); i++) {
     	if (IsValidNumber(token[i])) {
        	stack.push(stod(token[i]));
        } else if (token[i].length() == 1 && (token[i][0] == '+' || token[i][0] == '-' ||
          token[i][0] == '*' || token[i][0] == '/' || token[i][0] == '^') && stack.size() >= 2) {
			double operand2 = stack.top(); stack.pop();
            double operand1 = stack.top(); stack.pop();

            if (token[i][0] == '/' && operand2 == 0) {
              error = true;
              return -1;
            }

			stack.push(Calculate(operand1, operand2, token[i][0]));
        } else {
       		error = true;
            return -1;
        }
    }
	if (stack.size() != 1) { // or stacke is empty
    	error = true;
        return -1;
    }
    error = false;
    return stack.top();
}


double Calculate(double n1, double n2, char operation) {
	if (operation == '+') {
		return n1 + n2;
	} else if (operation == '-') {
		return n1 - n2;
	} else if (operation == '*') {
		return n1 * n2;
	} else if (operation == '/') {
		if (n2 == 0) return -1;
        return n1 / n2;
	} else if (operation == '^') {
		return pow(n1, n2);
	} else {
		return -1;
    }
}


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
