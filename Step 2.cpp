using namespace std;

int main() {
    vector<int> ascii;
    vector<string> codes;
    string first, second;
    string binary;

    while (cin >> first) {
        if (cin >> second) {
            ascii.push_back(stoi(first));
            codes.push_back(second);
        } else {
            binary = first;
        }
    }

    string current = "";
    list<char> result;

    for (int i = 0; i < binary.length(); i++) {
        current += binary[i];

        for (int j = 0; j < codes.size(); j++) {
            if (current == codes[j]) {
                result.push_back((char)ascii[j]);
                current = "";
                break;
            }
        }
    }

    for (char c : result) {
        cout << c;
    }
    cout << endl;

    return 0;
}
