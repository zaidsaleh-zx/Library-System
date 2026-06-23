#ifndef LIBRARY_H
#define LIBRARY_H
#include <iostream>
#include <fstream>
#include "Book.h"
#include "Member.h"
#include "Reservation.h"
#include "Transaction.h"
using namespace std;

class Library {
public:
    Book        catalog[50];
    Member      members[50];
    Reservation reservations[50];
    Transaction tx;
    int bookCount;
    int memberCount;
    int resCount;

    Library() {
        bookCount   = 0;
        memberCount = 0;
        resCount    = 0;
    }

    void addBook(Book b) {
        catalog[bookCount] = b;
        bookCount++;
    }

    void addMember(Member m) {
        members[memberCount] = m;
        memberCount++;
    }

    void showCatalog() {
        cout << "\n=== Book Catalog (" << bookCount << " books) ===" << endl;
        for (int i = 0; i < bookCount; i++) {
            catalog[i].display(i);
        }
    }

    void showMembers() {
        cout << "\n=== Members (" << memberCount << ") ===" << endl;
        for (int i = 0; i < memberCount; i++) {
            members[i].display(i);
        }
    }

    void showReservations() {
        cout << "\n=== Reservations (" << resCount << ") ===" << endl;
        if (resCount == 0) {
            cout << "No reservations yet." << endl;
            return;
        }
        for (int i = 0; i < resCount; i++) {
            reservations[i].display(i);
        }
    }

    // -------------------------------------------------------
    // FILE HANDLING — save all data to text files
    // -------------------------------------------------------
    void saveAll() {
        saveBooks();
        saveMembers();
        saveReservations();
        tx.saveToFile();
        cout << "Data saved successfully." << endl;
    }

    // Load all data from files (called on startup)
    void loadAll() {
        loadBooks();
        loadMembers();
        loadReservations();
        tx.loadFromFile();
    }

    // --- Books: books.txt ---
    // Format per line: title|authorName|genre|available
    void saveBooks() {
        ofstream file("books.txt");
        if (!file) { cout << "Error saving books." << endl; return; }
        file << bookCount << "\n";
        for (int i = 0; i < bookCount; i++) {
            file << catalog[i].title             << "|"
                 << catalog[i].author.getName()  << "|"
                 << catalog[i].category.getGenre() << "|"
                 << catalog[i].available          << "\n";
        }
        file.close();
    }

    void loadBooks() {
        ifstream file("books.txt");
        if (!file) return;
        file >> bookCount;
        file.ignore();
        for (int i = 0; i < bookCount; i++) {
            string title, author, genre, avail;
            getline(file, title,  '|');
            getline(file, author, '|');
            getline(file, genre,  '|');
            getline(file, avail);
            catalog[i] = Book(title, Author(author), Category(genre));
            catalog[i].available = (avail == "1");
        }
        file.close();
    }

    // --- Members: members.txt ---
    // Format per line: name|id|borrowedCount
    void saveMembers() {
        ofstream file("members.txt");
        if (!file) { cout << "Error saving members." << endl; return; }
        file << memberCount << "\n";
        for (int i = 0; i < memberCount; i++) {
            file << members[i].name          << "|"
                 << members[i].id            << "|"
                 << members[i].borrowedCount << "\n";
        }
        file.close();
    }

    void loadMembers() {
        ifstream file("members.txt");
        if (!file) return;
        file >> memberCount;
        file.ignore();
        for (int i = 0; i < memberCount; i++) {
            string name, idStr, borrowedStr;
            getline(file, name,       '|');
            getline(file, idStr,      '|');
            getline(file, borrowedStr);
            members[i] = Member(name, stoi(idStr));
            members[i].borrowedCount = stoi(borrowedStr);
        }
        file.close();
    }

    // --- Reservations: reservations.txt ---
    // Format per line: memberName|bookTitle|status
    void saveReservations() {
        ofstream file("reservations.txt");
        if (!file) { cout << "Error saving reservations." << endl; return; }
        file << resCount << "\n";
        for (int i = 0; i < resCount; i++) {
            file << reservations[i].memberName << "|"
                 << reservations[i].bookTitle  << "|"
                 << reservations[i].status     << "\n";
        }
        file.close();
    }

    void loadReservations() {
        ifstream file("reservations.txt");
        if (!file) return;
        file >> resCount;
        file.ignore();
        for (int i = 0; i < resCount; i++) {
            string member, book, status;
            getline(file, member, '|');
            getline(file, book,   '|');
            getline(file, status);
            reservations[i].set(member, book);
            reservations[i].status = status;
        }
        file.close();
    }
};

#endif
