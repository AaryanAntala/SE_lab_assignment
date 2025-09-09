#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

// Forward declarations
class Book;
class Transaction;

class User {
protected:
    string name;
    string address;
    string phone;

public:
    User(string name, string address, string phone)
        : name(name), address(address), phone(phone) {}

    virtual ~User() {}

    virtual string getDetails() const = 0;
};

class Subscriber : public User {
private:
    string subscriberId;
    vector<pair<string, Transaction>> borrowedBooks; // For simplicity, store book titles/IDs

public:
    Subscriber(string id, string name, string address, string phone)
        : User(name, address, phone), subscriberId(id) {}

    void borrowBook(const string& bookTitle, string issueDate, string dueDate) {
        // Create transaction and add to borrowed books
        Transaction transaction(bookTitle, issueDate, dueDate);
        borrowedBooks.push_back(make_pair(bookTitle, transaction));
        cout << "Book '" << bookTitle << "' borrowed successfully!" << endl;
    }
    
    void returnBook(const string& bookTitle, string returnDate) {
        auto it = find_if(borrowedBooks.begin(), borrowedBooks.end(),
                          [&bookTitle](const pair<string, Transaction>& p) { return p.first == bookTitle; });
        if (it != borrowedBooks.end()) {
            it->second.setReturnDate(returnDate);
            borrowedBooks.erase(it);
            cout << "Book '" << bookTitle << "' returned successfully!" << endl;
        } else {
            cout << "This book was not borrowed by the subscriber!" << endl;
        }
    }

    string getDetails() const override {
        return "Subscriber ID: " + subscriberId + 
               "\nName: " + name + 
               "\nAddress: " + address + 
               "\nPhone: " + phone;
    }
    
    bool operator==(const Subscriber& other) const {
        return subscriberId == other.subscriberId;
    }
    
    // Get borrowed books for display
    vector<pair<string, Transaction>> getBorrowedBooks() const {
        return borrowedBooks;
    }
};

class Staff : public User {
private:
    string staffId;
    string position;

public:
    Staff(string id, string pos, string name, string address, string phone)
        : User(name, address, phone), staffId(id), position(pos) {}

    string getDetails() const override {
        return "Staff ID: " + staffId +
               "\nName: " + name +
               "\nPosition: " + position +
               "\nAddress: " + address +
               "\nPhone: " + phone;
    }
    
    bool operator==(const Staff& other) const {
        return staffId == other.staffId;
    }
};

