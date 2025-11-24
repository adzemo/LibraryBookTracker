// library_book_tracker.cpp
// Simple Library Book Tracker (C++ & Basic DSA)
// Just copy this into VS Code and run it.
// Build: g++ -std=c++11 -O2 library_book_tracker.cpp -o tracker

#include <bits/stdc++.h>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    int year;
};

vector<Book> catalog;
int nextId = 1;
const string DATA_FILE = "books.txt";

// Trim whitespace
string trim(const string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Load data from file
void loadCatalog() {
    catalog.clear();
    ifstream in(DATA_FILE);

    if (!in.is_open()) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        // Format: id|year|title|author
        stringstream ss(line);
        string id_s, year_s, title, author;

        if (!getline(ss, id_s, '|')) continue;
        if (!getline(ss, year_s, '|')) continue;
        if (!getline(ss, title, '|')) continue;
        if (!getline(ss, author, '|')) continue;

        Book b;
        b.id = stoi(id_s);
        b.year = stoi(year_s);
        b.title = trim(title);
        b.author = trim(author);

        catalog.push_back(b);
        nextId = max(nextId, b.id + 1);
    }
    in.close();
}

// Save data to file
void saveCatalog() {
    ofstream out(DATA_FILE);
    if (!out.is_open()) {
        cout << "Error saving data.\n";
        return;
    }

    for (auto &b : catalog) {
        out << b.id << "|" << b.year << "|" << b.title << "|" << b.author << "\n";
    }
    out.close();
}

// Add a book
void addBook() {
    string title, author, year_s;
    cout << "Enter title: ";
    getline(cin, title);
    title = trim(title);

    if (title.empty()) {
        cout << "Title cannot be empty.\n";
        return;
    }

    cout << "Enter author: ";
    getline(cin, author);

    cout << "Enter year: ";
    getline(cin, year_s);
    int year = 0;
    try { year = stoi(year_s); } catch (...) { year = 0; }

    Book b = { nextId++, title, author, year };
    catalog.push_back(b);

    cout << "Book added! (ID: " << b.id << ")\n";
    saveCatalog();
}

// Case-insensitive contains
bool ci_contains(string text, string pattern) {
    transform(text.begin(), text.end(), text.begin(), ::tolower);
    transform(pattern.begin(), pattern.end(), pattern.begin(), ::tolower);
    return text.find(pattern) != string::npos;
}

// Search book by title
void searchByTitle() {
    string query;
    cout << "Enter title or part of it: ";
    getline(cin, query);

    query = trim(query);
    if (query.empty()) {
        cout << "Empty query.\n";
        return;
    }

    bool found = false;
    for (auto &b : catalog) {
        if (ci_contains(b.title, query)) {
            cout << "[" << b.id << "] " << b.title << " — " << b.author 
                 << " (" << b.year << ")\n";
            found = true;
        }
    }

    if (!found) cout << "No matching books found.\n";
}

// Remove by ID
void removeById() {
    string id_s;
    cout << "Enter ID to remove: ";
    getline(cin, id_s);

    int id = 0;
    try { id = stoi(id_s); } catch (...) { id = 0; }

    for (int i = 0; i < (int)catalog.size(); i++) {
        if (catalog[i].id == id) {
            cout << "Removing: " << catalog[i].title << "\n";
            catalog.erase(catalog.begin() + i);
            saveCatalog();
            return;
        }
    }

    cout << "Book with ID " << id << " not found.\n";
}

// Display all books sorted by title
void displayAll() {
    if (catalog.empty()) {
        cout << "No books in catalog.\n";
        return;
    }

    vector<Book> sortedCatalog = catalog;

    sort(sortedCatalog.begin(), sortedCatalog.end(), [](const Book &a, const Book &b) {
        string A = a.title, B = b.title;
        transform(A.begin(), A.end(), A.begin(), ::tolower);
        transform(B.begin(), B.end(), B.begin(), ::tolower);
        return A < B;
    });

    cout << "\n=== Book Catalog (" << sortedCatalog.size() << " books) ===\n";
    for (auto &b : sortedCatalog) {
        cout << "[" << b.id << "] " << b.title 
             << " — " << b.author << " (" << b.year << ")\n";
    }
}

// Menu
void showMenu() {
    cout << "\n=== Library Book Tracker ===\n"
         << "1. Add Book\n"
         << "2. Search by Title\n"
         << "3. Remove by ID\n"
         << "4. Display All\n"
         << "5. Exit\n"
         << "Choose option: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    loadCatalog();

    string choice_s;
    while (true) {
        showMenu();
        getline(cin, choice_s);

        int choice = 0;
        try { choice = stoi(choice_s); } catch (...) { choice = 0; }

        switch (choice) {
            case 1: addBook(); break;
            case 2: searchByTitle(); break;
            case 3: removeById(); break;
            case 4: displayAll(); break;
            case 5:
                cout << "Saving and exiting...\n";
                saveCatalog();
                return 0;
            default:
                cout << "Invalid option.\n";
        }
    }
}
