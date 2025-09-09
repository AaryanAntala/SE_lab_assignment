#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Forward declarations
class Subscriber;

class Book{
    private:
        string title;
        string author;
        string category;
        string publisher;
        int stock;
        vector<Subscriber>issuedTo;
    public:
        Book(string title, string author, string category, string publisher, int stock){
            this->title = title;
            this->author = author;
            this->category = category;
            this->publisher = publisher;
            this->stock = stock;
        }
        string getTitle() const {
            return title;
        }
        string getAuthor() const {
            return author;
        }
        string getCategory() const {
            return category;
        }
        string getPublisher() const {
            return publisher;
        }
        int getStock() const {
            return stock;
        }
        string getDetails() const {
            return "Title: " + title + ", Author: " + author + ", Category: " + category + ", Publisher: " + publisher + ", Stock: " + to_string(stock);
        }
        void issueTo(const Subscriber& subscriber){
            if(stock > 0){
                issuedTo.push_back(subscriber);
                stock--;
            } else {
                cout << "Book out of stock!" << endl;
            }
        }
        void takeBack(const Subscriber& subscriber){
            
            stock++;
            cout << "Book returned successfully!" << endl;
        }
        
        bool operator==(const Book& other) const {
            return title == other.title && author == other.author;
        }
};