#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;



class Catalog{
    public:
        vector<Book> books;
        void addBook(const Book& book){
            books.push_back(book);
        }
        
        void removeBook(const Book& book){
            books.erase(std::remove(books.begin(), books.end(), book), books.end());
        }
        

        vector<Book> searchByTitle(const string& title){
            vector<Book> results;
            for(const auto& book : books){
                if(book.getTitle() == title){
                    results.push_back(book);
                }
            }
            return results;
        }
        vector<Book> searchByAuthor(const string& author){
            vector<Book> results;
            for(const auto& book : books){
                if(book.getAuthor() == author){
                    results.push_back(book);
                }
            }
            return results;
        }
        
        vector<Book>searchByCategory(const string& category){
            vector<Book> results;
            for(const auto& book : books){
                if(book.getCategory() == category){
                    results.push_back(book);
                }
            }
            return results;
        }
};