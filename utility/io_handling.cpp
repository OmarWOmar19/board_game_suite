#include <iostream>
#include "io_handling.h"

using namespace std;

void show_error_message(const string& message) {
    cout << "\a" << "\033[31m" << "Error: " << message << "\033[0m" << "\n";
}
