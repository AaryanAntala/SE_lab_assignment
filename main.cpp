#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

#include "transaction.cpp"
#include "book.cpp"
#include "user.cpp"
#include "catalog.cpp"
#include "library.cpp"

using namespace std;

void printSeparator() {
    cout << "\n" << string(30, '=') << "\n";
}

void printTitle(const string& title) {
    cout << "\n" << title << "\n";
    cout << string(title.length(), '-') << "\n";
}

void displayBookDetails(const vector<Book>& books) {
    if (books.empty()) {
        cout << "No books found.\n";
        return;
    }
    
    for (const auto& book : books) {
        cout << "  " << book.getDetails() << "\n";
    }
}

int main() {
    printSeparator();
    cout << "LIBRARY MANAGEMENT SYSTEM DEMO  \n";
    printSeparator();

    // Create staff members
    printTitle("Creating Staff Members");
    Staff manager("M001", "Manager", "Alice Johnson", "123 Main St", "555-0001");
    Staff librarian1("L001", "Librarian", "Bob Smith", "456 Oak Ave", "555-0002");
    Staff librarian2("L002", "Assistant Librarian", "Carol Davis", "789 Pine Rd", "555-0003");

    cout << " Manager created:\n" << manager.getDetails() << "\n\n";
    cout << " Librarian 1 created:\n" << librarian1.getDetails() << "\n\n";
    cout << " Librarian 2 created:\n" << librarian2.getDetails() << "\n\n";

    // Create library
    printTitle("Creating Library");
    Library cityLibrary("City Central Library", "100 Library Street, Downtown", manager);
    cout << " Library 'City Central Library' created successfully!\n";

    // Create and add books to catalog
    printTitle("Adding Books to Catalog");
    Book book1("The Great Gatsby", "F. Scott Fitzgerald", "Fiction", "Scribner", 5);
    Book book2("To Kill a Mockingbird", "Harper Lee", "Fiction", "J.B. Lippincott", 3);
    Book book3("1984", "George Orwell", "Dystopian Fiction", "Secker & Warburg", 4);
    Book book4("Pride and Prejudice", "Jane Austen", "Romance", "T. Egerton", 2);
    Book book5("The Catcher in the Rye", "J.D. Salinger", "Fiction", "Little, Brown", 3);
    Book book6("Introduction to Algorithms", "Thomas H. Cormen", "Computer Science", "MIT Press", 2);
    Book book7("Clean Code", "Robert C. Martin", "Programming", "Prentice Hall", 4);

    cityLibrary.addBook(book1);
    cityLibrary.addBook(book2);
    cityLibrary.addBook(book3);
    cityLibrary.addBook(book4);
    cityLibrary.addBook(book5);
    cityLibrary.addBook(book6);
    cityLibrary.addBook(book7);

    cout << " Added 7 books to the library catalog:\n";
    cout << "  • " << book1.getDetails() << "\n";
    cout << "  • " << book2.getDetails() << "\n";
    cout << "  • " << book3.getDetails() << "\n";
    cout << "  • " << book4.getDetails() << "\n";
    cout << "  • " << book5.getDetails() << "\n";
    cout << "  • " << book6.getDetails() << "\n";
    cout << "  • " << book7.getDetails() << "\n";

    // Create subscribers
    printTitle("Registering Subscribers");
    Subscriber subscriber1("S001", "John Doe", "321 Elm St", "555-1001");
    Subscriber subscriber2("S002", "Jane Smith", "654 Maple Ave", "555-1002");
    Subscriber subscriber3("S003", "Mike Wilson", "987 Cedar Ln", "555-1003");

    cityLibrary.registerSubscriber(subscriber1);
    cityLibrary.registerSubscriber(subscriber2);
    cityLibrary.registerSubscriber(subscriber3);

    cout << " Registered 3 subscribers:\n";
    cout << subscriber1.getDetails() << "\n\n";
    cout << subscriber2.getDetails() << "\n\n";
    cout << subscriber3.getDetails() << "\n\n";

    // Create catalog for searching
    Catalog catalog;
    catalog.addBook(book1);
    catalog.addBook(book2);
    catalog.addBook(book3);
    catalog.addBook(book4);
    catalog.addBook(book5);
    catalog.addBook(book6);
    catalog.addBook(book7);

    // Demonstrate catalog search functionality
    printTitle("Catalog Search Demonstrations");
    
    cout << " Searching by title '1984':\n";
    vector<Book> searchResults = catalog.searchByTitle("1984");
    displayBookDetails(searchResults);

    cout << "\n Searching by author 'Jane Austen':\n";
    searchResults = catalog.searchByAuthor("Jane Austen");
    displayBookDetails(searchResults);

    cout << "\n Searching by category 'Fiction':\n";
    searchResults = catalog.searchByCategory("Fiction");
    displayBookDetails(searchResults);

    cout << "\n Searching by category 'Computer Science':\n";
    searchResults = catalog.searchByCategory("Computer Science");
    displayBookDetails(searchResults);

    // Demonstrate book borrowing
    printTitle("Book Borrowing Operations");
    
    cout << " John Doe borrowing 'The Great Gatsby':\n";
    book1.issueTo(subscriber1);
    subscriber1.borrowBook("The Great Gatsby", "2024-01-15", "2024-02-15");
    cout << "Current stock of 'The Great Gatsby': " << book1.getStock() << "\n";

    cout << "\n Jane Smith borrowing '1984':\n";
    book3.issueTo(subscriber2);
    subscriber2.borrowBook("1984", "2024-01-16", "2024-02-16");
    cout << "Current stock of '1984': " << book3.getStock() << "\n";

    cout << "\n Mike Wilson borrowing 'Clean Code':\n";
    book7.issueTo(subscriber3);
    subscriber3.borrowBook("Clean Code", "2024-01-17", "2024-02-17");
    cout << "Current stock of 'Clean Code': " << book7.getStock() << "\n";

    cout << "\n John Doe trying to borrow another copy of 'Pride and Prejudice':\n";
    book4.issueTo(subscriber1);
    subscriber1.borrowBook("Pride and Prejudice", "2024-01-18", "2024-02-18");
    cout << "Current stock of 'Pride and Prejudice': " << book4.getStock() << "\n";

    // Demonstrate book returning
    printTitle("Book Return Operations");
    
    cout << " John Doe returning 'The Great Gatsby':\n";
    subscriber1.returnBook("The Great Gatsby", "2024-02-10");
    book1.takeBack(subscriber1);
    cout << "Current stock of 'The Great Gatsby': " << book1.getStock() << "\n";

    cout << "\n Jane Smith returning '1984':\n";
    subscriber2.returnBook("1984", "2024-02-14");
    book3.takeBack(subscriber2);
    cout << "Current stock of '1984': " << book3.getStock() << "\n";

    // Demonstrate trying to return a book that wasn't borrowed
    cout << "\n Mike Wilson trying to return 'The Great Gatsby' (which he didn't borrow):\n";
    subscriber3.returnBook("The Great Gatsby", "2024-02-20");

    // Test stock management
    printTitle("Stock Management Tests");
    
    cout << " Testing stock depletion - Borrowing all copies of 'Pride and Prejudice':\n";
    cout << "Initial stock: " << book4.getStock() << "\n";
    
    // Try to borrow more books than available
    for (int i = 1; i <= 4; i++) {
        cout << "\nAttempt " << i << " to borrow 'Pride and Prejudice':\n";
        book4.issueTo(subscriber1);
        cout << "Remaining stock: " << book4.getStock() << "\n";
    }

    // Display final status
    printTitle("Final Library Status");
    
    cout << " Current book stocks:\n";
    cout << "  • The Great Gatsby: " << book1.getStock() << " copies\n";
    cout << "  • To Kill a Mockingbird: " << book2.getStock() << " copies\n";
    cout << "  • 1984: " << book3.getStock() << " copies\n";
    cout << "  • Pride and Prejudice: " << book4.getStock() << " copies\n";
    cout << "  • The Catcher in the Rye: " << book5.getStock() << " copies\n";
    cout << "  • Introduction to Algorithms: " << book6.getStock() << " copies\n";
    cout << "  • Clean Code: " << book7.getStock() << " copies\n";

    printTitle("Staff Management");
    
    cout << " Hiring additional staff:\n";
    Staff newLibrarian("L003", "Part-time Librarian", "David Brown", "147 Birch St", "555-0004");
    cityLibrary.hireStaff(newLibrarian);
    cout << " New staff member hired:\n" << newLibrarian.getDetails() << "\n";

 

    return 0;
}
