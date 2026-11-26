# include <iostream>
# include <string>
# include "BinaryTreeLL.h"
using namespace std;
int main() {
	BinaryTreeLL<int> b;
	b.setRoot(3);
	b.setLeftChild(3,4);
	b.setRightChild(3,5);
	b.setLeftChild(4,7);
	b.setLeftChild(7,2);
	b.setLeftChild(5,6);
	b.setRightChild(5,9);
	cout<<"root: "<<b.getRoot();
	cout<<"Parent: "<<b.FindParent(5)<<endl;
	b.removeNode(9);
	cout<<"Isexternal: "<<b.isExternalNode(6)<<endl;
	cout<<"isinternal: "<<b.isInternalNode(4)<<endl;
	cout<<"sibling: "<<b.getSibling(4)<<endl;
	cout<<"preorder: "<<endl;
	b.preOrder();
	cout<<endl;
	cout<<"postorder: "<<endl;
	b.postOrder();
	cout<<endl;
	cout<<"inorder: "<<endl;
	b.inOrder();
	cout<<endl;
	cout<<"leve; order: "<<endl;
	b.levelOrder();
	cout<<endl;
	cout<<"display descendents: ";
	b.displayDescendents(5);
	cout<<endl;
	cout<<"height of tree: "<<b.heightOfTree()<<endl;
	cout<<"parenthesized veiw: ";
	b.displayParenthesized();
	cout<<endl;
	cout<<"display ancestor: ";
	b.displayAncestors(5);
	cout<<endl;
	cout<<"width of trree: "<<b.widthOfTree()<<endl;
	cout<<"max: "<<b.findMax()<<endl;
	cout<<"min: "<<b.findMin()<<endl;
	cout<<"fullBtree: "<<b.isFullBTree()<<endl;
	cout<<"count smaller: "<<b.countSmaller(3)<<endl;
	cout<<"count equal: "<<b.countEqual(5)<<endl;
	cout<<"count in range: "<<b.countInRange(3,5)<<endl;
	cout<<"sum greater: "<<b.SumGreater(4)<<endl;
	cout<<"count nodes at level: "<<b.countNodesAtLevel(1)<<endl;
	cout<<"iscompletebtree: "<<b.isCompleteBinaryTree()<<endl;
	BinaryTreeLL<int> d = b;
	d.levelOrder();
//	BinaryTreeLL<int> e;
//	e.getMirrorImage();
	//e.levelOrder();
	return 0;
	   }
