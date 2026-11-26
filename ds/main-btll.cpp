#include <iostream>
#include "BinaryTreeLL.h"
using namespace std;

int main()
{
    BinaryTreeLL<int> tree;

    tree.setRoot(10);

    tree.setLeftChild(10, 20);
    tree.setRightChild(10, 30);

    tree.setLeftChild(20, 40);
    tree.setRightChild(20, 50);

    tree.setLeftChild(30, 60);
    tree.setRightChild(30, 70);

    cout << "Binary Tree:" << endl;
    tree.displayParenthesized();

    cout << "\n\nPath from root to 50: ";
    tree.displayPath(50);

    cout << "\n\nPath from root to 60: ";
    tree.displayPath(60);

    cout << "\n\nPath from root to 100: ";
    tree.displayPath(100);

    cout << endl;

    return 0;
}