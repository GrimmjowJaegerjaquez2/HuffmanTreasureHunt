// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: ______________________  &  ______________________
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.
const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}

// Reads a whole file (text or binary) into a string of bytes.
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }

// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.
string solveStep1() {
    string text = readFile("s1_text.txt");

    map<char, int> freq;
    for (int i = 0; i < text.length(); i++) {
        freq[text[i]]++;
    }

    vector<char> chars;
    vector<int> counts;
    for (pair<char, int> item : freq) {
        chars.push_back(item.first);
        counts.push_back(item.second);
    }

    for (int i = 0; i < counts.size(); i++) {
        for (int j = 0; j < counts.size() - 1; j++) {
            bool shouldSwap = false;
            if (counts[j] < counts[j + 1]) {
                shouldSwap = true;
            } else if (counts[j] == counts[j + 1] && chars[j] > chars[j + 1]) {
                shouldSwap = true;
            }

            if (shouldSwap) {
                swap(counts[j], counts[j + 1]);
                swap(chars[j], chars[j + 1]);
            }
        }
    }

    string answer = "";
    for (int i = 0; i < chars.size(); i++) {
        answer += chars[i];
    }

    return answer;
}



string solveStep2() {
    vector<string> parts = partsOf("s2_table.txt");

    istringstream partA(parts[0]);
    map<string, char> codeToChar;
    int asciiVal;
    string code;

    while (partA >> asciiVal >> code) {
        codeToChar[code] = (char)asciiVal;
    }

    string binary = onlyBits(parts[1]);

    string decoded = "";
    string current = "";
    for (int i = 0; i < binary.length(); i++) {
        current += binary[i];
        if (codeToChar.count(current) > 0) {
            decoded += codeToChar[current];
            current = "";
        }
    }

    return decoded;
}


string solveStep3() { vector<string> parts = partsOf("clue1_codebook.txt");

    istringstream partA(parts[0]);
    map<string, char> codeToChar;
    int asciiVal;
    string code;

    while (partA >> asciiVal >> code) {
        codeToChar[code] = (char)asciiVal;
    }

    string binary = onlyBits(parts[1]);

    string decoded = "";
    string current = "";
    for (int i = 0; i < binary.length(); i++) {
        current += binary[i];
        if (codeToChar.count(current) > 0) {
            decoded += codeToChar[current];
            current = "";
        }
    }

    return decoded;
}
    

string solveStep4() {
    using Item = pair<int, char>;
    priority_queue<Item, vector<Item>, greater<Item>> pq;

    ifstream file("s4_queue.txt");
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        int number;
        char letter;
        if (ss >> number >> letter) {
            pq.push({number, letter});
        }
    }

    string result = "";
    while (!pq.empty()) {
        Item smallest = pq.top();
        result += smallest.second;
        pq.pop();
    }

    return result;
}

struct Node {
    int freq;
    int id;
    char ch;

    Node* left;
    Node* right;
    };

    struct Compare {
    bool operator()(Node* a, Node* b) {
    if (a->freq != b->freq) {
        return a->freq > b->freq;
        }

    return a->id > b->id;
    }
    };


void generateCodes(Node* node, string code, map<char, string>& codes) {
    if (node == nullptr) {
        return;
    }

    if (node->left == nullptr && node->right == nullptr) {
        codes[node->ch] = code;
        return;
    }

    generateCodes(node->left, code + "0", codes);
    generateCodes(node->right, code + "1", codes);
}
 

string solveStep5() {
    ifstream file("s5_freq.txt");

    priority_queue<Node*, vector<Node*>, Compare> pq;

    int ascii;
    int freq;
    int id = 0;

    while (file >> ascii >> freq) {
        Node* node = new Node();

        node->freq = freq;
        node->id = id++;
        node->ch = (char)ascii;
        node->left = nullptr;
        node->right = nullptr;

        pq.push(node);
    }

    if (pq.empty()) {
        return "";
    }

    while (pq.size() > 1) {
        Node* a = pq.top();
        pq.pop();

        Node* b = pq.top();
        pq.pop();

        Node* parent = new Node();

        parent->freq = a->freq + b->freq;
        parent->id = id++;
        parent->ch = '\0';
        parent->left = a;
        parent->right = b;

        pq.push(parent);
    }

    map<char, string> codes;
    generateCodes(pq.top(), "", codes);

    string answer = "";

    for (auto item : codes) {
        answer += item.second;
    }

    return answer;
}

string solveStep6() {
    vector<string> parts = partsOf("clue2_frequency_scroll.txt");

    istringstream partA(parts[0]);
    map<int, int> freqMap;
    string line;
    int ascii;
    int freq;

    while (getline(partA, line)) {
        if (line.empty() || line[0] == '#') continue;
        stringstream ss(line);
        if (ss >> ascii >> freq) {
            freqMap[ascii] = freq;
        }
    }

    priority_queue<Node*, vector<Node*>, Compare> pq;
    int id = 0;

    for (auto item : freqMap) {
        Node* node = new Node();

        node->freq = item.second;
        node->id = id++;
        node->ch = (char)item.first;
        node->left = nullptr;
        node->right = nullptr;

        pq.push(node);
    }

    if (pq.empty()) {
        return "";
    }

    while (pq.size() > 1) {
        Node* a = pq.top();
        pq.pop();

        Node* b = pq.top();
        pq.pop();

        Node* parent = new Node();

        parent->freq = a->freq + b->freq;
        parent->id = id++;
        parent->ch = '\0';
        parent->left = a;
        parent->right = b;

        pq.push(parent);
    }

    map<char, string> charToCode;
    generateCodes(pq.top(), "", charToCode);

    map<string, char> codeToChar;
    for (auto item : charToCode) {
        codeToChar[item.second] = item.first;
    }

    string binary = onlyBits(parts[1]);

    string decoded = "";
    string current = "";
    for (int i = 0; i < binary.length(); i++) {
        current += binary[i];
        if (codeToChar.count(current) > 0) {
            decoded += codeToChar[current];
            current = "";
        }
    }

    return decoded;
}

void  serializeTree(Node* node, string& result) {
    if (node == nullptr) {
        return ;

    }

    if (node-> left == nullptr && node->right == nullptr) {
        result += '1';

        int ascii = (unsigned char)node->ch;

        for (int i = 7; i >= 0; i--) {
            result = ((ascii >> i) & 1) + '0';
        }
    }
   
    else {
        result += '0';

        serializeTree(node->left, result);
        serializeTree(node->right, result);
    }
}

string solveStep7()  {  
    vector <string> parts = partsOf("s7_freq.txt");
    istringstream input(parts[0]);

    map <int, int> freqMap;

    string line;
    int ascii;
    int freq;

    while (getline(input, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        stringstream ss(line);
        
        if (ss >> ascii >> freq) {
            freqMap[ascii] = freq;
        }
    }
        priority_queue<Node*, vector<Node*>, Compare> pq;

    int id = 0;

    for (auto item : freqMap) {

        Node* node = new Node();

        node->freq = item.second;
        node->id = id++;
        node->ch = (char)item.first;

        node->left = nullptr;
        node->right = nullptr;

        pq.push(node);
    }

    if (pq.empty()) {
        return "";
    }


    while (pq.size() > 1) {

        Node* a = pq.top();
        pq.pop();

        Node* b = pq.top();
        pq.pop();

        Node* parent = new Node();

        parent->freq = a->freq + b->freq;
        parent->id = id++;
        parent->ch = '\0';

        parent->left = a;
        parent->right = b;

        pq.push(parent);
    }

    string result = "";

    serializeTree(pq.top(), result);

    return result;

}
string solveStep8()  { /* clue3_tree_map.txt     (in clue3.zip) */ return ""; }
string solveStep9()  { /* s9_bits.txt            */ return ""; }
string solveStep10() { /* clue4_sealed_box.huff  (in clue4.zip) */ return ""; }
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ return ""; }
string solveStep12() { /* s12_input.txt -> also save your file as s12.huff */ return ""; }

// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and its stage key
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        default: cout << "Steps are 1-12\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";
    return 0;
}