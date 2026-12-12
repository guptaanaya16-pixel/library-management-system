#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <stdexcept>
using namespace std;

class Book {





public:
    int id;
    string title, author;
    bool issued;

     Book() : id(0), issued(false) {}

     Book(int i, string t, string a)
         : id(i), title(t), author(a), issued(false) {}
};

class Library {
    map<int, Book> books;

public:
    Library() {
        load();
    }

     void addBook(int id, const string& title, const string& author) {
         if (id <= 0 || title.empty() || author.empty())
             throw invalid_argument("Enter valid book details.");

         if (books.count(id))
             throw runtime_error("Book ID already exists.");

         books.emplace(id, Book(id, title, author));
         save();
         cout << "Book added successfully.\\n";
     }

     void listBooks() const {
         if (books.empty()) {
             cout << "No books available.\\n";
             return;
         }

         for (const auto& entry : books) {
             const Book& b = entry.second;
             cout << b.id << " | " << b.title << " | " << b.author
                  << " | " << (b.issued ? "Issued" : "Available") << "\\n";
         }
     }

     void searchBook(int id) const {
         auto it = books.find(id);
         if (it == books.end())
             throw runtime_error("Book not found.");

         const Book& b = it->second;
         cout << b.id << " | " << b.title << " | " << b.author
              << " | " << (b.issued ? "Issued" : "Available") << "\\n";
     }

     void issueBook(int id) {
         auto it = books.find(id);
         if (it == books.end())
             throw runtime_error("Book not found.");

         if (it->second.issued)
             throw runtime_error("Book is already issued.");

         it->second.issued = true;
         save();
         cout << "Book issued successfully.\\n";
     }

     void returnBook(int id) {
         auto it = books.find(id);
         if (it == books.end())
             throw runtime_error("Book not found.");

         if (!it->second.issued)
             throw runtime_error("Book was not issued.");

         it->second.issued = false;
         save();
         cout << "Book returned successfully.\\n";
     }

     void save() const {
         ofstream out("library.txt");
         if (!out)
             throw runtime_error("Unable to save library data.");

         for (const auto& entry : books) {
             const Book& b = entry.second;
             out << b.id << "|" << b.title << "|" << b.author
                 << "|" << b.issued << "\\n";
         }
     }

     void load() {
         ifstream in("library.txt");
         string line;

         while (getline(in, line)) {





             size_t p1 = line.find('|');
             size_t p2 = line.find('|', p1 + 1);
             size_t p3 = line.find('|', p2 + 1);

             if (p1 == string::npos || p2 == string::npos ||
                 p3 == string::npos)
                 continue;

             int id = stoi(line.substr(0, p1));
             string title = line.substr(p1 + 1, p2 - p1 - 1);
             string author = line.substr(p2 + 1, p3 - p2 - 1);
             bool issued = (line.substr(p3 + 1) == "1");

             Book b(id, title, author);
             b.issued = issued;
             books[id] = b;
         }
     }
};

int main() {
    Library library;
    int choice, id;
    string title, author;

     do {
         cout << "\\n--- LIBRARY MANAGEMENT SYSTEM ---\\n";
         cout << "1. Add book\\n2. List books\\n3. Search book\\n";
         cout << "4. Issue book\\n5. Return book\\n0. Exit\\n";
         cout << "Enter choice: ";

         if (!(cin >> choice))
             break;

         try {
             switch (choice) {
                 case 1:
                     cout << "Enter ID: ";
                     cin >> id;
                     cin.ignore();
                     cout << "Enter title: ";
                     getline(cin, title);
                     cout << "Enter author: ";
                     getline(cin, author);
                     library.addBook(id, title, author);
                     break;

                  case 2:
                      library.listBooks();
                      break;

                  case 3:
                      cout << "Enter ID: ";
                      cin >> id;
                      library.searchBook(id);
                      break;

                  case 4:
                      cout << "Enter ID: ";
                      cin >> id;
                      library.issueBook(id);
                      break;

                  case 5:
                      cout << "Enter ID: ";
                      cin >> id;
                      library.returnBook(id);
                      break;

                  case 0:
                      cout << "Exiting application.\\n";
                      break;

                 default:
                     cout << "Invalid menu choice.\\n";
             }
         } catch (const exception& e) {
             cout << "Error: " << e.what() << "\\n";
         }

     } while (choice != 0);

     return 0;
}
