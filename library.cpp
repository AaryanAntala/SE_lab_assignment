#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Forward declarations
class Book;
class Catalog;
class Subscriber;
class Staff;

class Library{
    private:
        string name;
        string address;
        Catalog catalog;
        vector<Subscriber> subscribers;
        vector<Staff> staff;
        Staff manager;

    public:
        Library(string name, string address, Staff manager) : name(name), address(address), manager(manager) {
            // Constructor with member initialization list
        }
        void addBook(const Book& book){
            catalog.addBook(book);
        }
        void removeBook(const Book& book){
            catalog.removeBook(book);
        }
        void registerSubscriber(const Subscriber& subscriber){
            subscribers.push_back(subscriber);
        }
        void unregisterSubscriber(const Subscriber& subscriber){
            subscribers.erase(remove(subscribers.begin(), subscribers.end(), subscriber), subscribers.end());
        }
        void hireStaff(const Staff& staffMember){
            staff.push_back(staffMember);
        }
        void removeStaff(const Staff& staffMember){
            staff.erase(remove(staff.begin(), staff.end(), staffMember), staff.end());
        }
};