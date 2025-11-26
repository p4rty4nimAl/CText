#include <iostream>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;

void getUserInput(string request, string& response) {
    // Outputs request, user types a response which is stored in 'response'.
    cout << request;
    getline(cin, response);
}

void getUserYN(string request, bool& response) {
    // Prompts user for a yes/no answer. Response contains 'true', if user selects 'y', else false.
    string userInput;
    do {
        cout << request;
        getline(cin, userInput);
    } while (userInput != "y" && userInput != "n");
    response = userInput == "y";
}

void getUserInputInt(string request, int& response) {
    // Outputs request, user types a response which is stored in 'response' as an int.
    // On failure to cast, calls itself with the same arguments.
    string unsafeInput;
    getUserInput(request, unsafeInput);
    // convert to int
    // If first character is a digit, can proceed without throwing.
    if (!isdigit(unsafeInput[0])) {
        cout << "Invalid integer." << endl;
        return getUserInputInt(request, response);
    }
    size_t i;
    response = std::stoi(unsafeInput, &i);
    if (i != unsafeInput.size()) {
        cout << "Invalid integer." << endl;
        getUserInputInt(request, response);
    }

}