#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// first i want to code how the viginere cipher works, then i will add the column and row permutation

string vigenereEncrypt(const string& plaintext, const string& key) {
    string ciphertext = "";
    int keyLength = key.length();
    int keyIndex = 0;

    for (size_t i = 0; i < plaintext.length(); ++i) {
        char c = plaintext[i];
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            char k = isupper(key[keyIndex % keyLength]) ? toupper(key[keyIndex % keyLength]) : tolower(key[keyIndex % keyLength]);
            int shift = k - base;
            ciphertext += (c - base + shift) % 26 + base;
            keyIndex++;
        }
        else {
            ciphertext += c; // this is to preserve non-alphabetic characters
        }
    }
    return ciphertext;
}

string vigenereDecrypt(const string& ciphertext, const string& key) {
    string plaintext = "";
    int keyLength = key.length();
    int keyIndex = 0;

    for (size_t i = 0; i < ciphertext.length(); ++i) {
        char c = ciphertext[i];
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            char k = isupper(key[keyIndex % keyLength]) ? toupper(key[keyIndex % keyLength]) : tolower(key[keyIndex % keyLength]);
            int shift = k - base;
            plaintext += (c - base - shift + 26) % 26 + base;
            keyIndex++;
        }
        else {
            plaintext += c;
        }
    }
    return plaintext;
}

//now for the permutation helper: generate Column/Row order from Key
vector<int> getKeyOrder(const string& permKey) {
    int len = permKey.length();
    vector<pair<char, int>> chars(len);
    for (int i = 0; i < len; ++i) {
        chars[i] = { permKey[i], i };
    }
    // i then programmed it to sort alphabetically to determine read/write order
    sort(chars.begin(), chars.end());
    vector<int> order(len);
    for (int i = 0; i < len; ++i) {
        order[i] = chars[i].second;
    }
    return order;
}

//now for the column permutation type, which is a bit more complex than the row permutation because it involves reading/writing in a columnar fashion

string columnEncrypt(const string& text, const string& permKey) {
    int cols = permKey.length();
    int rows = (text.length() + cols - 1) / cols;
    vector<string> grid(rows, string(cols, ' '));

    int idx = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (idx < text.length()) {
                grid[r][c] = text[idx++];
            }
            else {
				grid[r][c] = '_'; // padding character for empty spaces to maintain grid structure
            }
        }
    }

    vector<int> order = getKeyOrder(permKey);
    string result = "";
    for (int c : order) {
        for (int r = 0; r < rows; ++r) {
            result += grid[r][c];
        }
    }
    return result;
}

string columnDecrypt(const string& ciphertext, const string& permKey) {
    int cols = permKey.length();
    int rows = ciphertext.length() / cols;
    vector<vector<char>> grid(rows, vector<char>(cols));
    vector<int> order = getKeyOrder(permKey);

    int idx = 0;
    for (int c : order) {
        for (int r = 0; r < rows; ++r) {
            if (idx < ciphertext.length()) {
                grid[r][c] = ciphertext[idx++];
            }
        }
    }

    string result = "";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            result += grid[r][c];
        }
    }
    // remove padding characters from the end of the result
    while (!result.empty() && result.back() == '_') {
        result.pop_back();
    }
    return result;
}

// now for the row permutation type, which is simpler than the column permutation because it involves reading/writing in a row-wise fashion

string rowEncrypt(const string& text, const string& permKey) {
    int rows = permKey.length();
    int cols = (text.length() + rows - 1) / rows;
    vector<string> grid(rows, string(cols, ' '));

    int idx = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (idx < text.length()) {
                grid[r][c] = text[idx++];
            }
            else {
                grid[r][c] = '_';
            }
        }
    }

    vector<int> order = getKeyOrder(permKey);
    string result = "";
    for (int r : order) {
        result += grid[r];
    }
    return result;
}

string rowDecrypt(const string& ciphertext, const string& permKey) {
    int rows = permKey.length();
    int cols = ciphertext.length() / rows;
    vector<vector<char>> grid(rows, vector<char>(cols));
    vector<int> order = getKeyOrder(permKey);

    int idx = 0;
    for (int r : order) {
        for (int c = 0; c < cols; ++c) {
            if (idx < ciphertext.length()) {
                grid[r][c] = ciphertext[idx++];
            }
        }
    }

    string result = "";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            result += grid[r][c];
        }
    }
    while (!result.empty() && result.back() == '_') {
        result.pop_back();
    }
    return result;
}

// now for

void runEncryptionPipeline() {
    string plaintext, vigKey, colKey, rowKey;
    char useCol, useRow;

    cout << "\n--- ENCRYPTION PIPELINE ---\n";
    cout << "Enter target plaintext: ";
    cin.ignore();
    getline(cin, plaintext);

    cout << "Enter Vigenere Secret Key: ";
    cin >> vigKey;

    string intermediate = vigenereEncrypt(plaintext, vigKey);
    cout << "[Intermediate] After Vigenere Substitution: " << intermediate << "\n";

    cout << "Apply Column Permutation? (y/n): ";
    cin >> useCol;
    if (useCol == 'y' || useCol == 'Y') {
        cout << "Enter Column Permutation Key: ";
        cin >> colKey;
        intermediate = columnEncrypt(intermediate, colKey);
        cout << "[Intermediate] After Column Permutation: " << intermediate << "\n";
    }

    cout << "Apply Row Permutation? (y/n): ";
    cin >> useRow;
    if (useRow == 'y' || useRow == 'Y') {
        cout << "Enter Row Permutation Key: ";
        cin >> rowKey;
        intermediate = rowEncrypt(intermediate, rowKey);
        cout << "[Intermediate] After Row Permutation: " << intermediate << "\n";
    }

    cout << "\n==============================\n";
    cout << "FINAL CIPHERTEXT: " << intermediate << "\n";
    cout << "==============================\n";
}

void runDecryptionPipeline() {
    string ciphertext, vigKey, colKey, rowKey;
    char useCol, useRow;

    cout << "\n--- DECRYPTION PIPELINE ---\n";
    cout << "Enter target ciphertext: ";
    cin.ignore();
    getline(cin, ciphertext);

    cout << "Apply Row Permutation Reversal? (y/n): ";
    cin >> useRow;
    if (useRow == 'y' || useRow == 'Y') {
        cout << "Enter Row Permutation Key: ";
        cin >> rowKey;
        ciphertext = rowDecrypt(ciphertext, rowKey);
        cout << "[Intermediate] After Row Reversal: " << ciphertext << "\n";
    }

    cout << "Apply Column Permutation Reversal? (y/n): ";
    cin >> useCol;
    if (useCol == 'y' || useCol == 'Y') {
        cout << "Enter Column Permutation Key: ";
        cin >> colKey;
        ciphertext = columnDecrypt(ciphertext, colKey);
        cout << "[Intermediate] After Column Reversal: " << ciphertext << "\n";
    }

    cout << "Enter Vigenere Secret Key: ";
    cin >> vigKey;

    string finalPlaintext = vigenereDecrypt(ciphertext, vigKey);

    cout << "\n==============================\n";
    cout << "FINAL PLAINTEXT: " << finalPlaintext << "\n";
    cout << "==============================\n";
}

int main() {
    int choice;
    do {
        cout << "\n=== VIGENERE CIPHER MULTI-ROUND SYSTEM ===\n";
        cout << "1. Encrypt\n";
        cout << "2. Decrypt\n";
        cout << "3. Exit\n";
        cout << "Select mode (1-3): ";
        cin >> choice;

        switch (choice) {
        case 1:
            runEncryptionPipeline();
            break;
        case 2:
            runDecryptionPipeline();
            break;
        case 3:
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);

    return 0;
}