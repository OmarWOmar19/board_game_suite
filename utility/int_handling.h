#ifndef INT_HANDLING
#define INT_HANDLING

#include <string>

using namespace std;

int read_number(const string& prompt);
int read_choice(const string& prompt, const string& error_message, int from, int to);

#endif