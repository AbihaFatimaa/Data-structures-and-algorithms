# include <iostream>
# include <string>
# include "booklibraray.h"
using namespace std;
int main()
{
    LibraryBST library;

    int choice;
    int id;
    string title, author;
    double price, minPrice, maxPrice;

    do
    {
        cout << "\n\n===== CITY LIBRARY SYSTEM =====\n";
        cout << "1. Add a new book\n";
        cout << "2. Find a book\n";
        cout << "3. View complete catalog\n";
        cout << "4. Remove a book\n";
        cout << "5. Display books by price range\n";
        cout << "6. Quit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "\nEnter Book ID: ";
            cin >> id;

            cin.ignore();

            cout << "Enter Title: ";
            getline(cin, title);

            cout << "Enter Author: ";
            getline(cin, author);

            cout << "Enter Price: ";
            cin >> price;

            if (library.addBook(id, title, author, price))
                cout << "\nBook added successfully!\n";
            else
                cout << "\nBook ID already exists!\n";

            break;

        case 2:
            cout << "\nEnter Book ID to search: ";
            cin >> id;

            library.findBook(id);
            break;

        case 3:
            library.showCatalog();
            break;

        case 4:
            cout << "\nEnter Book ID to remove: ";
            cin >> id;

            library.removeBook(id);
            break;

        case 5:
            cout << "\nEnter minimum price: ";
            cin >> minPrice;

            cout << "Enter maximum price: ";
            cin >> maxPrice;

            library.displayByPrice(minPrice, maxPrice);
            break;

        case 6:
            cout << "\nExiting Library System...\n";
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
