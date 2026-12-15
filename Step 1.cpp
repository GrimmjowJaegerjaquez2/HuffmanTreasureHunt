#include <iostream>
using namespace std;

int main() {
    string text;
    getline(cin, text);

    int commas = 0;
    int spaces = 0;
    int letters = 0;

    for (unsigned char c : text) {
        if (c == ',') {
            commas++;
        } else if (c == ' ') {
            spaces++;
        } else if (isalpha(c)) {
            letters++;
        }
    }

    cout << commas << '\n';
    cout << spaces << '\n';
    cout << letters << '\n';

    return 0;
}
