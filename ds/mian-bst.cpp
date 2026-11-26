# include "BST.h"
#include<iostream>
#include<string>
using namespace std;
int main()
{
    BST<int> tree;

    int pre[] = {50, 30, 20, 40, 70, 60, 80};
    int in[] = {20, 30, 40, 50, 60, 70, 80};

    tree.buildFromPreIn(pre, in, 7);

    cout << "Constructed using Preorder + Inorder\n";

    cout << "Preorder: ";
    tree.preOrder();

    cout << "\nInorder: ";
    tree.inOrder();

    cout << "\nPostorder: ";
    tree.postOrder();

    int post[] = {20, 40, 30, 60, 80, 70, 50};

    tree.buildFromPostIn(post, in, 7);

    cout << "\n\nConstructed using Postorder + Inorder\n";

    cout << "Preorder: ";
    tree.preOrder();

    cout << "\nInorder: ";
    tree.inOrder();

    cout << "\nPostorder: ";
    tree.postOrder();

    return 0;
}