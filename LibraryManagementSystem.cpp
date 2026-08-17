#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    bool issued;

    Book() {
        id = 0;
        title = "";
        author = "";
        issued = false;
    }

    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        issued = false;
    }

    void display() {
        cout << "\nBook ID     : " << id;
        cout << "\nTitle       : " << title;
        cout << "\nAuthor      : " << author;
        cout << "\nStatus      : "
             << (issued ? "Issued" : "Available") << endl;
        cout << "----------------------------------\n";
    }
};

class Library {
private:
    Book books[100];
    int count;

public:
    Library() {
        count = 0;
        loadBooks();
    }

    void loadBooks() {
        ifstream file("books.txt");

        if (!file)
            return;

        int id;
        string title, author;
        int status;

        while (file >> id >> status) {
            file.ignore();

            getline(file, title);
            getline(file, author);

            books[count] = Book(id, title, author);
            books[count].issued = (status == 1);

            count++;

            if (count >= 100)
                break;
        }

        file.close();
    }

    void saveBooks() {
        ofstream file("books.txt");

        for (int i = 0; i < count; i++) {
            file << books[i].id << " "
                 << (books[i].issued ? 1 : 0) << endl;
            file << books[i].title << endl;
            file << books[i].author << endl;
        }

        file.close();
    }

    void addBook() {
        if (count >= 100) {
            cout << "\nLibrary is full!\n";
            return;
        }

        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (books[i].id == id) {
                cout << "Book ID already exists!\n";
                return;
            }
        }

        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        books[count] = Book(id, title, author);
        count++;

        saveBooks();

        cout << "\nBook added successfully!\n";
    }

    void displayBooks() {
        if (count == 0) {
            cout << "\nNo books available.\n";
            return;
        }

        cout << "\n========== ALL BOOKS ==========\n";

        for (int i = 0; i < count; i++) {
            books[i].display();
        }
    }

    void issueBook() {
        int id;

        cout << "\nEnter Book ID to issue: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (books[i].id == id) {

                if (books[i].issued) {
                    cout << "Book is already issued!\n";
                } else {
                    books[i].issued = true;
                    saveBooks();
                    cout << "Book issued successfully!\n";
                }

                return;
            }
        }

        cout << "Book not found!\n";
    }

    void returnBook() {
        int id;

        cout << "\nEnter Book ID to return: ";
        cin >> id;

        for (int i = 0; i < count; i++) {
            if (books[i].id == id) {

                if (!books[i].issued) {
                    cout << "Book is already available!\n";
                } else {
                    books[i].issued = false;
                    saveBooks();
                    cout << "Book returned successfully!\n";
                }

                return;
            }
        }

        cout << "Book not found!\n";
    }

    void searchBook() {
        string keyword;

        cin.ignore();

        cout << "\nEnter title or author to search: ";
        getline(cin, keyword);

        bool found = false;

        for (int i = 0; i < count; i++) {

            if (books[i].title.find(keyword) != string::npos ||
                books[i].author.find(keyword) != string::npos) {

                books[i].display();
                found = true;
            }
        }

        if (!found) {
            cout << "\nNo matching book found.\n";
        }
    }
};

int main() {
    Library library;
    int choice;

    do {
        cout << "\n\n====================================\n";
        cout << "       LIBRARY MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search Book\n";
        cout << "6. Exit\n";
        cout << "====================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                library.addBook();
                break;

            case 2:
                library.displayBooks();
                break;

            case 3:
                library.issueBook();
                break;

            case 4:
                library.returnBook();
                break;

            case 5:
                library.searchBook();
                break;

            case 6:
                cout << "\nThank you for using Library Management System!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}