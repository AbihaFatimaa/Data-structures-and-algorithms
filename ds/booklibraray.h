#ifndef BOOKLIBRARY_H
#define BOOKLIBRARAY_H
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

class BookNode
{
public:
    int bookID;
    string title;
    string author;
    double price;

    BookNode* left;
    BookNode* right;

    BookNode(int id, string t, string a, double p)
    {
        bookID = id;
        title = t;
        author = a;
        price = p;
        left = nullptr;
        right = nullptr;
    }
};

class LibraryBST
{
private:
    BookNode* root;

    // Recursive helper for destructor
    void destroy(BookNode* b)
    {
        if (b == nullptr)
            return;

        destroy(b->left);
        destroy(b->right);

        delete b;
    }

    // Recursive helper for displaying catalog
    void showCatalog(BookNode* b)
    {
        if (b == nullptr)
            return;

        showCatalog(b->left);

        cout << "\nBook ID: " << b->bookID;
        cout << "\nTitle: " << b->title;
        cout << "\nAuthor: " << b->author;
        cout << "\nPrice: Rs. " << b->price;
        cout << "\n-------------------------";

        showCatalog(b->right);
    }

    // Find minimum node in a subtree
    BookNode* findMinNode(BookNode* b)
    {
        if (b == nullptr)
            return nullptr;

        if (b->left == nullptr)
            return b;

        return findMinNode(b->left);
    }

    // Helper for price range display
    void displayByPrice(BookNode* b, double minPrice,
                        double maxPrice)
    {
        if (b == nullptr)
            return;

        // Visit left subtree
        displayByPrice(b->left, minPrice, maxPrice);

        // Check current book
        if (b->price >= minPrice && b->price <= maxPrice)
        {
            cout << "\nBook ID: " << b->bookID;
            cout << "\nTitle: " << b->title;
            cout << "\nAuthor: " << b->author;
            cout << "\nPrice: Rs. " << b->price;
            cout << "\n-------------------------";
        }

        // Visit right subtree
        displayByPrice(b->right, minPrice, maxPrice);
    }

public:

    // Default constructor
    LibraryBST()
    {
        root = nullptr;
    }

    // Destructor
    ~LibraryBST()
    {
        destroy(root);
        root = nullptr;
    }

    // Task 1.1: Insert a new book
    bool addBook(int id, string title, string author, double price)
    {
        BookNode* newNode = new BookNode(id, title, author, price);

        if (root == nullptr)
        {
            root = newNode;
            return true;
        }

        BookNode* current = root;
        BookNode* parent = nullptr;

        while (current != nullptr)
        {
            parent = current;

            if (id == current->bookID)
            {
                delete newNode;
                return false;
            }
            else if (id < current->bookID)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        if (id < parent->bookID)
            parent->left = newNode;
        else
            parent->right = newNode;

        return true;
    }

    // Task 1.1: Search for a book
    bool findBook(int id)
    {
        BookNode* current = root;

        while (current != nullptr)
        {
            if (id == current->bookID)
            {
                cout << "\nBook Found!";
                cout << "\nBook ID: " << current->bookID;
                cout << "\nTitle: " << current->title;
                cout << "\nAuthor: " << current->author;
                cout << "\nPrice: Rs. " << current->price;
                cout << endl;

                return true;
            }
            else if (id < current->bookID)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }

        cout << "\nBook not found!\n";
        return false;
    }

    // Task 1.1: Display complete catalog
    void showCatalog()
    {
        if (root == nullptr)
        {
            cout << "\nCatalog is empty!\n";
            return;
        }

        cout << "\n========== BOOK CATALOG ==========\n";

        showCatalog(root);

        cout << endl;
    }

    // Task 1.2: Remove a book
    bool removeBook(int id)
    {
        BookNode* current = root;
        BookNode* parent = nullptr;

        // Search for the node
        while (current != nullptr && current->bookID != id)
        {
            parent = current;

            if (id < current->bookID)
                current = current->left;
            else
                current = current->right;
        }

        if (current == nullptr)
        {
            cout << "\nBook not found!\n";
            return false;
        }

        // CASE 1: Node has no children (leaf)
        if (current->left == nullptr && current->right == nullptr)
        {
            if (current == root)
                root = nullptr;

            else if (parent->left == current)
                parent->left = nullptr;

            else
                parent->right = nullptr;

            delete current;
        }

        // CASE 2: Node has only right child
        else if (current->left == nullptr)
        {
            if (current == root)
                root = current->right;

            else if (parent->left == current)
                parent->left = current->right;

            else
                parent->right = current->right;

            delete current;
        }

        // CASE 2: Node has only left child
        else if (current->right == nullptr)
        {
            if (current == root)
                root = current->left;

            else if (parent->left == current)
                parent->left = current->left;

            else
                parent->right = current->left;

            delete current;
        }

        // CASE 3: Node has two children
        else
        {
            // Find inorder successor
            BookNode* successorParent = current;
            BookNode* successor = current->right;

            while (successor->left != nullptr)
            {
                successorParent = successor;
                successor = successor->left;
            }

            // Copy successor's data
            current->bookID = successor->bookID;
            current->title = successor->title;
            current->author = successor->author;
            current->price = successor->price;

            // Remove successor from its original position
            if (successorParent->left == successor)
                successorParent->left = successor->right;
            else
                successorParent->right = successor->right;

            delete successor;
        }

        cout << "\nBook removed successfully!\n";
        return true;
    }

    // Task 1.3: Display books within price range
    void displayByPrice(double minPrice, double maxPrice)
    {
        if (minPrice > maxPrice)
        {
            cout << "\nInvalid price range!\n";
            return;
        }

        cout << "\n===== BOOKS WITHIN PRICE RANGE =====\n";

        displayByPrice(root, minPrice, maxPrice);
    }
};

#endif
// ================= MAIN FUNCTION =================

