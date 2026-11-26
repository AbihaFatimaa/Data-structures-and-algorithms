#include "AVL.h"
# include<iostream>
using namespace std;
int main()
{
    AVL<int> tree;

    tree.insert(30);
    tree.insert(20);
    tree.insert(10);
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    cout << "Inorder: ";
    tree.inorder();

    cout << "Preorder: ";
    tree.preOrder();

    cout << "Postorder: ";
    tree.postOrder();

    cout << "Height: " << tree.getHeight() << endl;

    cout << "Balance Factor: "
         << tree.getBalance() << endl;

    if (tree.search(25))
        cout << "Found!\n";
    else
        cout << "Not found!\n";

    tree.remove(20);

    cout << "After deletion: ";
    tree.inorder();

    return 0;
}