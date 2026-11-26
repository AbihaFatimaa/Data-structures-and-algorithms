#include <iostream>
using namespace std;

class BSTNode
{
public:
    int data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int value)
    {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

class BST
{
private:
    BSTNode* root;

    // Destructor helper
    void destroy(BSTNode* b)
    {
        if (b == nullptr)
            return;

        destroy(b->left);
        destroy(b->right);

        delete b;
    }

    // Task 2.1: Find minimum
    int findMin(BSTNode* b)
    {
        if (b == nullptr)
            return -1;

        if (b->left == nullptr)
            return b->data;

        return findMin(b->left);
    }

    // Task 2.1: Find maximum
    int findMax(BSTNode* b)
    {
        if (b == nullptr)
            return -1;

        if (b->right == nullptr)
            return b->data;

        return findMax(b->right);
    }

    // Task 2.2: Count leaf nodes
    int countLeaves(BSTNode* b)
    {
        if (b == nullptr)
            return 0;

        if (b->left == nullptr && b->right == nullptr)
            return 1;

        return countLeaves(b->left) +
               countLeaves(b->right);
    }

    // Task 2.3: Sum values at a given level
    int sumAtLevel(BSTNode* b, int level)
    {
        if (b == nullptr)
            return 0;

        if (level == 0)
            return b->data;

        return sumAtLevel(b->left, level - 1) +
               sumAtLevel(b->right, level - 1);
    }

    // Task 2.5: Helper to print root-to-leaf paths
    void printPathsWithSum(BSTNode* b, int K,
                           int path[], int index,
                           int sum, bool& found)
    {
        if (b == nullptr)
            return;

        // Store current node in path
        path[index] = b->data;

        // Update running sum
        sum = sum + b->data;

        // Check whether current node is a leaf
        if (b->left == nullptr && b->right == nullptr)
        {
            if (sum == K)
            {
                found = true;

                for (int i = 0; i <= index; i++)
                {
                    cout << path[i];

                    if (i < index)
                        cout << " -> ";
                }

                cout << endl;
            }

            return;
        }

        // Visit left and right subtrees
        printPathsWithSum(b->left, K, path,
                          index + 1, sum, found);

        printPathsWithSum(b->right, K, path,
                          index + 1, sum, found);
    }

    // Task 2.4: Duplicate every node as right child
    void duplicateRight(BSTNode* b)
    {
        if (b == nullptr)
            return;

        // Save original right child
        BSTNode* oldRight = b->right;

        // Create duplicate
        BSTNode* duplicate = new BSTNode(b->data);

        // Duplicate becomes right child
        b->right = duplicate;

        // Original right subtree becomes
        // duplicate's right subtree
        duplicate->right = oldRight;

        // Duplicate's left is already nullptr

        // Process original left subtree
        duplicateRight(b->left);

        // Process original right subtree
        duplicateRight(duplicate->right);
    }

public:

    // Default constructor
    BST()
    {
        root = nullptr;
    }

    // Destructor
    ~BST()
    {
        destroy(root);
        root = nullptr;
    }

    // Insert an integer
    void insert(int value)
    {
        BSTNode* newNode = new BSTNode(value);

        if (root == nullptr)
        {
            root = newNode;
            return;
        }

        BSTNode* current = root;
        BSTNode* parent = nullptr;

        while (current != nullptr)
        {
            parent = current;

            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (value < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;
    }

    // Search
    bool search(int value)
    {
        BSTNode* current = root;

        while (current != nullptr)
        {
            if (value == current->data)
                return true;

            else if (value < current->data)
                current = current->left;

            else
                current = current->right;
        }

        return false;
    }

    // Remove a value
    bool remove(int value)
    {
        BSTNode* current = root;
        BSTNode* parent = nullptr;

        while (current != nullptr && current->data != value)
        {
            parent = current;

            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (current == nullptr)
            return false;

        // Case 1: Leaf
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

        // Case 2: Only right child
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

        // Case 2: Only left child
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

        // Case 3: Two children
        else
        {
            BSTNode* successorParent = current;
            BSTNode* successor = current->right;

            while (successor->left != nullptr)
            {
                successorParent = successor;
                successor = successor->left;
            }

            current->data = successor->data;

            if (successorParent->left == successor)
                successorParent->left = successor->right;
            else
                successorParent->right = successor->right;

            delete successor;
        }

        return true;
    }

    // Task 2.1: Public findMin
    int findMin()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!\n";
            return -1;
        }

        return findMin(root);
    }

    // Task 2.1: Public findMax
    int findMax()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty!\n";
            return -1;
        }

        return findMax(root);
    }

    // Task 2.2: Public countLeaves
    int countLeaves()
    {
        return countLeaves(root);
    }

    // Task 2.3: Public sumAtLevel
    int sumAtLevel(int level)
    {
        if (level < 0)
            return 0;

        return sumAtLevel(root, level);
    }

    // Task 2.4: Public duplicateRight
    void duplicateRight()
    {
        duplicateRight(root);
    }

    // Task 2.5: Public printPathsWithSum
    void printPathsWithSum(int K)
    {
        int path[100];
        bool found = false;

        printPathsWithSum(root, K, path, 0, 0, found);

        if (!found)
        {
            cout << "No path found with sum "
                 << K << endl;
        }
    }

    // Display tree using inorder traversal
    void display()
    {
        display(root);
        cout << endl;
    }

private:

    void display(BSTNode* b)
    {
        if (b == nullptr)
            return;

        display(b->left);
        cout << b->data << " ";
        display(b->right);
    }
};


// ================= DRIVER PROGRAM =================

int main()
{
    BST tree;

    int choice;
    int value;
    int level;
    int K;

    do
    {
        cout << "\n===== COURIER PARCEL SYSTEM =====\n";
        cout << "1. Insert tracking number\n";
        cout << "2. Search tracking number\n";
        cout << "3. Remove tracking number\n";
        cout << "4. Find minimum\n";
        cout << "5. Find maximum\n";
        cout << "6. Count leaf nodes\n";
        cout << "7. Sum at a given level\n";
        cout << "8. Duplicate every node to right\n";
        cout << "9. Print paths with given sum\n";
        cout << "10. Display BST\n";
        cout << "11. Quit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter tracking number: ";
            cin >> value;

            tree.insert(value);
            cout << "Inserted successfully!\n";
            break;

        case 2:
            cout << "Enter tracking number: ";
            cin >> value;

            if (tree.search(value))
                cout << "Parcel found!\n";
            else
                cout << "Parcel not found!\n";

            break;

        case 3:
            cout << "Enter tracking number: ";
            cin >> value;

            if (tree.remove(value))
                cout << "Parcel removed!\n";
            else
                cout << "Parcel not found!\n";

            break;

        case 4:
            cout << "Minimum: " << tree.findMin() << endl;
            break;

        case 5:
            cout << "Maximum: " << tree.findMax() << endl;
            break;

        case 6:
            cout << "Number of leaf nodes: "
                 << tree.countLeaves() << endl;
            break;

        case 7:
            cout << "Enter level: ";
            cin >> level;

            cout << "Sum at level " << level << ": "
                 << tree.sumAtLevel(level) << endl;
            break;

        case 8:
            tree.duplicateRight();
            cout << "Every node duplicated!\n";
            break;

        case 9:
            cout << "Enter target sum K: ";
            cin >> K;

            tree.printPathsWithSum(K);
            break;

        case 10:
            cout << "Inorder traversal: ";
            tree.display();
            break;

        case 11:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 11);

    return 0;
}
