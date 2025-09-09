#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Transaction{
    public:
        string bookTitle;
        string issueDate;
        string dueDate;
        string returnDate;
        
        Transaction(string bookTitle, string issueDate, string dueDate)
            : bookTitle(bookTitle), issueDate(issueDate), dueDate(dueDate), returnDate("") {}
        
        void setReturnDate(const string& date) {
            returnDate = date;
        }
};