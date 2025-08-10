#include <iostream>
#include <string>
#include <map>
using namespace std;

// Caesar Cipher Functions
string caesarEncrypt(const string& text, int key) {
    string result;
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += (c - base + key) % 26 + base;
        } else {
            result += c;
        }
    }
    return result;
}

string caesarDecrypt(const string& text, int key) {
    return caesarEncrypt(text, 26 - (key % 26));
}

// Modified Caesar Cipher Functions
string modifiedCaesarEncrypt(const string& text, int key) {
    string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    map<char, char> encrypt_map;
    int len = letters.length();

    for (int i = 0; i < len; i++) {
        encrypt_map[letters[i]] = letters[(i + key) % len];
    }

    string result;
    for (char c : text) {
        result += encrypt_map.count(c) ? encrypt_map[c] : c;
    }
    return result;
}

string modifiedCaesarDecrypt(const string& text, int key) {
    string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    map<char, char> decrypt_map;
    int len = letters.length();

    for (int i = 0; i < len; i++) {
        decrypt_map[letters[i]] = letters[(i - key + len) % len];
    }

    string result;
    for (char c : text) {
        result += decrypt_map.count(c) ? decrypt_map[c] : c;
    }
    return result;
}

// Vigenère Cipher Functions
string vigenereEncrypt(const string& text, const string& key) {
    string result;
    int j = 0;
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            char k = toupper(key[j % key.length()]) - 'A';
            result += (c - base + k) % 26 + base;
            j++;
        } else {
            result += c;
        }
    }
    return result;
}

string vigenereDecrypt(const string& text, const string& key) {
    string result;
    int j = 0;
    for (char c : text) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            char k = toupper(key[j % key.length()]) - 'A';
            result += (c - base - k + 26) % 26 + base;
            j++;
        } else {
            result += c;
        }
    }
    return result;
}

// Vigenère Table Printer
void printVigenereTable() {
    cout << "\n---- Vigenère Table (Tabula Recta) ----\n   ";
    for (char c = 'A'; c <= 'Z'; c++) cout << c << " ";
    cout << "\n";

    for (int row = 0; row < 26; row++) {
        cout << (char)('A' + row) << ": ";
        for (int col = 0; col < 26; col++) {
            char val = (char)('A' + (row + col) % 26);
            cout << val << " ";
        }
        cout << "\n";
    }
}

// Main Program
int main() {
    int choice;
    string text, keyword;
    int shift;

    do {
        cout << "\n===== Cipher Menu =====\n";
        cout << "1. Caesar Cipher\n";
        cout << "2. Modified Caesar Cipher\n";
        cout << "3. Vigenère Cipher\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "\n--- Caesar Cipher ---\n";
                cout << "Enter text: ";
                getline(cin, text);
                cout << "Enter shift key: ";
                cin >> shift;
                cin.ignore();

                {
                    string encrypted = caesarEncrypt(text, shift);
                    string decrypted = caesarDecrypt(encrypted, shift);

                    cout << "Encrypted Text: " << encrypted << endl;
                    cout << "Decrypted Text: " << decrypted << endl;
                }
                break;

            case 2:
                cout << "\n--- Modified Caesar Cipher ---\n";
                cout << "Enter text: ";
                getline(cin, text);
                cout << "Enter shift key: ";
                cin >> shift;
                cin.ignore();

                {
                    string encrypted = modifiedCaesarEncrypt(text, shift);
                    string decrypted = modifiedCaesarDecrypt(encrypted, shift);

                    cout << "Encrypted Text: " << encrypted << endl;
                    cout << "Decrypted Text: " << decrypted << endl;
                }
                break;

            case 3:
                cout << "\n--- Vigenere Cipher ---\n";
                cout << "Enter text: ";
                getline(cin, text);
                cout << "Enter keyword: ";
                getline(cin, keyword);

                {
                    string encrypted = vigenereEncrypt(text, keyword);
                    string decrypted = vigenereDecrypt(encrypted, keyword);

                    cout << "Encrypted Text: " << encrypted << endl;
                    cout << "Decrypted Text: " << decrypted << endl;

                    printVigenereTable();
                }
                break;

            case 4:
                cout << "Exiting program. Goodbye!\n";
                break;

            default:
                cout << "Invalid option. Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}