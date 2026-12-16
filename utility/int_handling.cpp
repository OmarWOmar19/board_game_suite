#include <iostream>
#include <limits>

#include "int_handling.h"
#include "io_handling.h"

using namespace std;

int read_number(const string& prompt) {

    int number = 0;

    cout << prompt;
    cin >> number;

    while (cin.fail()) {

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << endl;

        show_error_message("invalid input");
        cout << "Please enter a numeric value!\n";

        cout << endl;

        cout << prompt;
        cin >> number;

    }

    return number;

}

int read_choice(const string& prompt, const string& error_message, int from, int to) {

    short choice = 0;

    do {

        choice = read_number(prompt);

        if (!(choice >= from && choice <= to)) {
            show_error_message(error_message);
            cout << endl;
        }

    } while (!(choice >= from && choice <= to));

    return choice;

}
