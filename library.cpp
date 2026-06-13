#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

using namespace std;

class Book {

private:
    int bookID;
    char title[50];
    char author[50];
    bool issued;

public:

    void addBook();
    void displayBook();

    int getBookID();
    char* getTitle();
    char* getAuthor();

    bool isIssued();

    void issueBook();
    void returnBook();
};

void Book::addBook() {

    cout << "Enter Book ID: ";
    cin >> bookID;

    cin.ignore();

    cout << "Enter Book Title: ";
    cin.getline(title, 50);

    cout << "Enter Author Name: ";
    cin.getline(author, 50);

    issued = false;
}

void Book::displayBook() {

    cout << left << setw(10) << bookID
         << setw(25) << title
         << setw(25) << author
         << setw(15) << (issued ? "Issued" : "Available")
         << endl;
}

int Book::getBookID() {
    return bookID;
}

char* Book::getTitle() {
    return title;
}

char* Book::getAuthor() {
    return author;
}

bool Book::isIssued() {
    return issued;
}

void Book::issueBook() {
    issued = true;
}

void Book::returnBook() {
    issued = false;
}

// Add Book
void addNewBook() {

    Book b;

    ofstream file("library.dat", ios::binary | ios::app);

    b.addBook();

    file.write((char*)&b, sizeof(b));

    file.close();

    cout << "\nBook Added Successfully!\n";
}

// Display All Books
void displayBooks() {

    Book b;

    ifstream file("library.dat", ios::binary);

    cout << "\n================ LIBRARY BOOK RECORDS ================\n";

    cout << left << setw(10) << "Book ID"
         << setw(25) << "Title"
         << setw(25) << "Author"
         << setw(15) << "Status"
         << endl;

    while(file.read((char*)&b, sizeof(b))) {

        b.displayBook();
    }

    file.close();
}

// Search by Title
void searchByTitle() {

    Book b;

    char searchTitle[50];

    bool found = false;

    ifstream file("library.dat", ios::binary);

    cin.ignore();

    cout << "Enter Book Title: ";
    cin.getline(searchTitle, 50);

    while(file.read((char*)&b, sizeof(b))) {

        if(strcmp(b.getTitle(), searchTitle) == 0) {

            cout << "\nBook Found:\n";

            cout << left << setw(10) << "Book ID"
                 << setw(25) << "Title"
                 << setw(25) << "Author"
                 << setw(15) << "Status"
                 << endl;

            b.displayBook();

            found = true;

            break;
        }
    }

    file.close();

    if(!found) {
        cout << "Book Not Found!\n";
    }
}

// Search by Author
void searchByAuthor() {

    Book b;

    char searchAuthor[50];

    bool found = false;

    ifstream file("library.dat", ios::binary);

    cin.ignore();

    cout << "Enter Author Name: ";
    cin.getline(searchAuthor, 50);

    while(file.read((char*)&b, sizeof(b))) {

        if(strcmp(b.getAuthor(), searchAuthor) == 0) {

            cout << "\nBook Found:\n";

            cout << left << setw(10) << "Book ID"
                 << setw(25) << "Title"
                 << setw(25) << "Author"
                 << setw(15) << "Status"
                 << endl;

            b.displayBook();

            found = true;
        }
    }

    file.close();

    if(!found) {
        cout << "No Books Found!\n";
    }
}

// Issue Book
void issueBook() {

    Book b;

    int id;

    bool found = false;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Book ID to Issue: ";
    cin >> id;

    while(file.read((char*)&b, sizeof(b))) {

        if(b.getBookID() == id) {

            if(b.isIssued()) {

                cout << "Book Already Issued!\n";
            }
            else {

                b.issueBook();

                int position = (int)file.tellg() - sizeof(b);

                file.seekp(position);

                file.write((char*)&b, sizeof(b));

                cout << "Book Issued Successfully!\n";
            }

            found = true;

            break;
        }
    }

    file.close();

    if(!found) {
        cout << "Book Not Found!\n";
    }
}

// Return Book
void returnBook() {

    Book b;

    int id;

    bool found = false;

    fstream file("library.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Book ID to Return: ";
    cin >> id;

    while(file.read((char*)&b, sizeof(b))) {

        if(b.getBookID() == id) {

            if(!b.isIssued()) {

                cout << "Book Already Available!\n";
            }
            else {

                b.returnBook();

                int position =(int)file.tellg() - sizeof(b);

                file.seekp(position);

                file.write((char*)&b, sizeof(b));

                cout << "Book Returned Successfully!\n";
            }

            found = true;

            break;
        }
    }

    file.close();

    if(!found) {
        cout << "Book Not Found!\n";
    }
}

int main() {

    int choice;

    do {

        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";

        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book by Title\n";
        cout << "4. Search Book by Author\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice) {

            case 1:
                addNewBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchByTitle();
                break;

            case 4:
                searchByAuthor();
                break;

            case 5:
                issueBook();
                break;

            case 6:
                returnBook();
                break;

            case 7:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 7);

    return 0;
}