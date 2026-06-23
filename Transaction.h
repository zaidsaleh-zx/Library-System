#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Transaction {
public:
    string logs[100];
    int count;

    Transaction() {
        count = 0;
    }

    void record(string entry) {
        logs[count] = entry;
        count++;
    }

    void showHistory() {
        if (count == 0) {
            cout << "No transactions yet." << endl;
            return;
        }
        cout << "Transaction History " << endl;
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". " << logs[i] << endl;
        }
    }

    // Save all transaction logs to a file (one entry per line)
    void saveToFile(string filename = "transactions.txt") {
        ofstream file(filename);
        if (!file) {
            cout << "Error: Could not save transactions." << endl;
            return;
        }
        file << count << "\n";
        for (int i = 0; i < count; i++) {
            file << logs[i] << "\n";
        }
        file.close();
    }

    // Load transaction logs from file
    void loadFromFile(string filename = "transactions.txt") {
        ifstream file(filename);
        if (!file) return;   // file doesn't exist yet — that's fine
        file >> count;
        file.ignore();
        for (int i = 0; i < count; i++) {
            getline(file, logs[i]);
        }
        file.close();
    }
};

#endif
