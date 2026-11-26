# ifndef BINARYTREELL_H
# define BINARYTREELL_H
# include <iostream>
# include "TNode.h"
# include <string>
# include "Queue.h"
# include "Stack.h"
using namespace std;
template <class T>
class BinaryTreeLL
{
	private:
		TNode <T> * root;
	public:
		//1
		BinaryTreeLL()
		{
			root = nullptr;
		}
		//2
		void setRoot(T d)
		{
			if(!root)
			{
				root = new TNode<T> (d);
			}
		}
		//3
		T getRoot()
		{
			return root->info;
		}
		//4
		TNode<T>* FindParent(TNode<T>* r, T v)
		{
		    if (r == nullptr)
		    {
		        return nullptr;
		    }
		    if ((r->left != nullptr && r->left->info == v) ||
		        (r->right != nullptr && r->right->info == v))
		    {
		        return r;
		    }
		    TNode<T>* l = FindParent(r->left, v);
		
		    if (l != nullptr)
		    {
		        return l;
		    }
		
		    return FindParent(r->right, v);
		}
		T FindParent(T v)
		{
			TNode<T>* t=FindParent(root, v);
			return t->info;
		}
		TNode<T>* FindNode(TNode<T>* r, T v)
		{
			if(r==nullptr)
			{
				return nullptr;
			}
			if(r->info ==v)
			{
				return r;
			}
			TNode<T>* l = FindNode(r->left, v);
			if(l != nullptr)
			{
				return l;
			}
			return FindNode(r->right,  v);
		}
		int isInternalNode(T node)
		{
			TNode<T>* t = FindNode(root, node);
			if(t==nullptr)
			{
				return 0;
			}
			if(t->left !=nullptr || t->right !=nullptr)
			{
				return 1;
			}
			return 0;
		}
		int isExternalNode(T node)
		{
			TNode<T>* t = FindNode(root, node);
			if(t==nullptr)
			{
				return 0;
			}
			if(t->left ==nullptr && t->right ==nullptr)
			{
				return 1;
			}
			return -1;
		}
		bool displayAncestors(TNode<T>* r, T v)
		{
		    if (r == nullptr)
		    {
		        return false;
		    }
		
		    if (r->info == v)
		    {
		        return true;
		    }
		    if (displayAncestors(r->left, v) || displayAncestors(r->right, v))
		    {
		        cout << r->info << " ";
		        return true;
		    }
		    return false;
		}
		void displayAncestors(T v)
		{
			bool a = displayAncestors(root, v);
		}
		void displayDescendents(TNode<T>* r)
		{
		    if (r == nullptr)
		    {
		        return;
		    }
		
		    cout << r->info << " ";
		
		    displayDescendents(r->left);
		    displayDescendents(r->right);
		}
		void displayDescendents(T v)
		{
		    TNode<T>* t = FindNode(root, v);
		
		    if (t == nullptr)
		    {
		        cout << "Node not found!";
		        return;
		    }
		
		    displayDescendents(t->left);
		    displayDescendents(t->right);
		}
		int heightOfTree(TNode<T>* r)
		{
		    if (r == nullptr)
		    {
		        return 0;
		    }
		
		    int lh = heightOfTree(r->left);
		    int rh = heightOfTree(r->right);
		
		    if (lh > rh)
		    {
		        return lh + 1;
		    }
		    else
		    {
		        return rh + 1;
		    }
		}
		int heightOfTree()
		{
			return heightOfTree(root);
		}
		void displayLevel(TNode<T>* r, int level)
		{
			if (r==nullptr)
			{
				return;
			}
			if(level == 1)
			{
				cout<<r->info<<" ";
				return;
			}
			displayLevel(r->left, level-1);
			displayLevel(r->right, level-1);
		}
		void setLeftChild(T p, T n)
		{
			TNode <T>*t = FindNode(root, p);
			if(t!=nullptr && t->left == nullptr)
			{
				t->left = new TNode<T>(n);
			}
		}
		void setRightChild(T p, T n)
		{
			TNode<T>* t = FindNode(root, p);
			if(t!=nullptr && t->right == nullptr)
			{
				t->right = new TNode<T>(n);
			}
		}
		int findLevelOfNode(TNode<T>* r, T v, int level)
		{
		    if (r == nullptr)
		    {
		        return 0;
		    }
		    if (r->info == v)
		    {
		        return level;
		    }
		    int l = findLevelOfNode(r->left, v, level + 1);
		
		    if (l != 0)
		    {
		        return l;
		    }
			return findLevelOfNode(r->right, v, level + 1);
		}
		void displayParenthesized(TNode<T>* r)
		{
		    if (r == nullptr)
		    {
		        return;
		    }
		    cout << r->info;
		    if (r->left != nullptr || r->right != nullptr)
		    {
		        cout << "(";
		        displayParenthesized(r->left);
		        cout << ",";
		        displayParenthesized(r->right);
		        cout << ")";
		    }
		}
		void displayParenthesized()
		{
			displayParenthesized(root);
		}
		void deleteSubtree(TNode<T>* r)
		{
			if(r==nullptr)
			{
				return;
			}
			deleteSubtree(r->left);
			deleteSubtree(r->right);
			delete r;
		}
		bool removeNode(TNode<T>*& r, T v)
		{
		    if (r == nullptr)
		    {
		        return false;
		    }
		    if (r->info == v)
		    {
		        deleteSubtree(r);
		        r = nullptr;
		        return true;
		    }
		    if (removeNode(r->left, v))
		    {
		        return true;
		    }
		    return removeNode(r->right, v);
		}
		bool removeNode(T v)
		{
			return removeNode(root, v);
		}
		bool isEmpty()
		{
			return (root==nullptr);
		}
		TNode<T>* getLeftChild(T n)
		{
			TNode<T>* t = FindNode(root, n);
			if(t==nullptr)
			{
				return nullptr;
			}
			return t->left;	
		}
		TNode<T>* getRightChild(T n)
		{
			TNode<T>* t = FindNode(root, n);
			if(t==nullptr)
			{
				return nullptr;
			}
			return t->right;	
		}
		bool isLeaf(T n)
		{
			TNode<T>* t = FindNode(root, n);
			if(t==nullptr)
			{
				return nullptr;
			}
			return(t->left==nullptr && t->right==nullptr);
		}
		T getSibling(T n)
		{
		    TNode<T>* p = FindParent(root, n);
		    if (p == nullptr)
		    {
		        return 0;
		    }
		    if (p->left != nullptr && p->left->info == n)
		    {
		        return p->right->info;
		    }
		    return p->left->info;
		}
		void updateNode(T o, T n)
		{
			TNode<T>* t = FindNode(o);
			if(t!=nullptr)
			{
				t->info = n;
			}
		}
		void preOrder(TNode<T>* r)
		{
			if(!r)
			{
				return;
			}
			cout<<r->info<<" ";
			preOrder(r->left);
			preOrder(r->right);
		}
		int countNodes(TNode<T>* r)
		{
		    if (r == nullptr)
		    {
		        return 0;
		    }
		    return 1 + countNodes(r->left) + countNodes(r->right);
		}
		int countLeaf(TNode<T>* r)
		{
			if(r==nullptr)
			{
				return 0;
			}
			if(r->left ==nullptr && r->right==nullptr)
			{
				return 1;
			}
			return countLeaf(r->left)+countLeaf(r->right);
		}
		int countInternalnode(TNode<T>* r)
		{
			if(r == nullptr)
			{
				return 0;
			}
			if(r->left==nullptr && r->right==nullptr)
			{
				return 0;
			}
			return 1 + countInternalnode(r->left)+countInternalnode(r->right);
		}
		int countNodeOneChild(TNode<T>* r)
		{
			if(r==nullptr)
			{
				return 0;
			}
			if((r->left == nullptr && r->right != nullptr) || (r->left != nullptr && r->right == nullptr))
		    {
		        return 1 + countNodeOneChild(r->left) + countNodeOneChild(r->right);
		    }

			return countNodeOneChild(r->left)+countNodeOneChild(r->right);
		}
		void displayLeaves(TNode<T>* r)
		{
			if(r==nullptr)
			{
				return;
			}
			if(r->left == nullptr && r->right == nullptr)
			{
				cout<<r->info<<" ";	
			}
			displayLeaves(r->left);
			displayLeaves(r->right);
		}
		void reverseLevelOrderPrint()
		{
		    if(root == nullptr)
		        return;
		    Queue<TNode<T>*> q;
		    Stack<TNode<T>*> s;
		    q.enqueue(root);
		    while(!q.isEmpty())
		    {
		        TNode<T>* temp = q.dequeue();
		        s.push(temp);
		        if(temp->right != nullptr)
		            q.enqueue(temp->right);
		        if(temp->left != nullptr)
		            q.enqueue(temp->left);
		    }
		    while(!s.isEmpty())
		    {
		        cout << s.top()->info << " ";
		        s.pop();
		    }
		}
		void preOrder()
		{
			preOrder(root);
		}
		void postOrder(TNode<T>* r)
		{
			if(!r)
			{
				return;
			}
			postOrder(r->left);
			postOrder(r->right);
			cout<<r->info<<" ";
		}
		void postOrder()
		{
			postOrder(root);
		}
		void inOrder(TNode<T>* r)
		{
			if(!r)
			{
				return;
			}
			preOrder(r->left);
			preOrder(r->right);
			cout<<r->info<<" ";
		}
		void inOrder()
		{
			inOrder(root);
		}
		void levelOrder(TNode<T> * r)
		{
			if(!r)
			{
				return;
			}
			Queue <TNode<T>* >q;
			q.enqueue(r);
			while (!q.isEmpty())
			{
				TNode<T>* temp = q.dequeue();
				if(temp->left)
				{
					q.enqueue(temp->left);
				}
				if(temp->right)
				{
					q.enqueue(temp->right);
				}
				cout<<temp->info<<" ";
			}
		}
		void levelOrder()
		{
			levelOrder(root);
		}
		void LevelOrder_level(TNode<T> *r)
		{
			if(!r)
			{
				return;
			}
			Queue <TNode<T>* >q;
			Queue <int>qc;
			qc.enqueue(1);
			q.enqueue(r);
			while (!q.isEmpty())
			{
				int count = qc.dequeue;
				TNode<T>* temp = q.dequeue;
				if(temp->left)
				{
					q.enqueue(temp->left);
					qc.enqueue(count+1);
				}
				if(temp->right)
				{
					q.enqueue(temp->right);
					qc.enqueue(count+1);
				}
				cout<<temp->info<<"-"<<count;
			}
		}
		void spiralOrder()
		{
		    if(root == nullptr)
		        return;
		
		    Stack<TNode<T>*> s1, s2;
		    s1.push(root);
		    while(!s1.isEmpty() || !s2.isEmpty())
		    {
		        while(!s1.isEmpty())
		        {
		            TNode<T>* temp = s1.top();
		            s1.pop();
		
		            cout << temp->info << " ";
		
		            if(temp->left != nullptr)
		                s2.push(temp->left);
		
		            if(temp->right != nullptr)
		                s2.push(temp->right);
		        }
		
		        while(!s2.isEmpty())
		        {
		            TNode<T>* temp = s2.top();
		            s2.pop();
		
		            cout << temp->info << " ";
		
		            if(temp->right != nullptr)
		                s1.push(temp->right);
		
		            if(temp->left != nullptr)
		                s1.push(temp->left);
		        }
		    }
		}
		bool displayPath(TNode<T>* r, T v, T path[], int& index)
		{
		    if(r == nullptr)
		        return false;
		    path[index] = r->info;
		    index++;
		    if(r->info == v)
		        return true;
		    if(displayPath(r->left, v, path, index) || displayPath(r->right, v, path, index))
		    {
		        return true;
		    }
		    index--;
		    return false;
		}
		void displayPath(T v)
		{
		    T path[100];
		    int index = 0;
		    if(displayPath(root, v, path, index))
		    {
		        for(int i = 0; i < index; i++)
		            cout << path[i] << " ";
		    }
		    else
		    {
		        cout << "Node not found!";
		    }
		}
		void clone(TNode<T>*r, TNode<T>* n)
		{
			if(r==nullptr)
			{
				return;
			}
			n->info = new TNode<T> (r->info);
			clone(r->left, n->left);
			clone(r->right, n->right);
		}
		BinaryTreeLL<T> operator = ( BinaryTreeLL<T> &r )
		{
			if(*this == r)
			{
				return *this;
			}
			BinaryTreeLL<T>n;
			clone(r, n);
			return n;
		}
		int widthOfTree(TNode<T>*r, int level, int target, int max)
		{
			if(r==nullptr)
			{
				return max;
			}
			int count=0;
			while(level==target)
			{
				if(r->left!=nullptr)
				{
					count+=1;
				}
				if(r->right!=nullptr)
				{
					count+=1;
				}
				level+=1;
			}
			if(count>max)
			{
				max = count;
			}
			return widthOfTree(r->left, level+1, target+1, max);
			
		}
		int widthOfTree()
		{
			return widthOfTree(root, 0, 0, 0);
		}
		T findMax(TNode<T>* r, int max)
		{
			if(r==nullptr)
			{
				return max;
			}
			if(max<r->info)
			{
				max = r->info;
			}
			return findMax(r->left, max);
			return findMax(r->right, max);
		}
		T findMax()
		{
			findMax(root, 0);
		}
		T findMin(TNode<T>* r, int min)
		{
			if(r==nullptr)
			{
				return min;
			}
			if(min>r->info)
			{
				min = r->info;
			}
			return findMin(r->left, min);
			return findMin(r->right, min);
		}
		T findMin()
		{
			findMin(root, findMax());
		}
		bool isFullBTree(TNode<T>* r)
		{
			if(r==nullptr)
			{
				return true;
			}
			if ((r->left!=nullptr && r->right!= nullptr)|| (r->left==nullptr && r->right==nullptr))
			{
				return true;
			}
			return false;
			return isFullBTree(r->left);
			return isFullBTree(r->right);
		}
		bool isFullBTree()
		{
			return isFullBTree(root);
		}
		int countSmaller(TNode<T>* r, int k)
		{
			if(r==nullptr)
			{
				return 0;
			}
			int count=0;
			if(r->info<k)
			{
				count +=1;
			}
			return count + countSmaller(r->left, k)+countSmaller(r->right,k);
		}
		int countSmaller(T k)
		{
			return countSmaller(root, k);
		}
		int countEqual(TNode<T>* r, int k)
		{
			if(r==nullptr)
			{
				return 0;
			}
			int count=0;
			if(r->info==k)
			{
				count +=1;
			}
			return count + countEqual(r->left, k)+countEqual(r->right,k);
		}
		int countEqual(T k)
		{
			return countEqual(root, k);
		}
		int countInRange(TNode<T>* r, int a, int b)
		{
			if(r==nullptr)
			{
				return 0;
			}
			int count=0;
			if(r->info>=a && r->info <=b)
			{
				count +=1;
			}
			return count + countInRange(r->left, a,b)+countInRange(r->right,a,b);
		}
		int countInRange(T a, T b)
		{
			return countInRange(root, a,b);
		}
		int SumGreater(TNode<T>* r, int k)
		{
			if(r==nullptr)
			{
				return 0;
			}
			int sum=0;
			if(r->info>k)
			{
				sum += r->info;
			}
			return sum + SumGreater(r->left, k)+SumGreater(r->right,k);
		}
		int SumGreater(T k)
		{
			return SumGreater(root, k);
		}
		int countNodesAtLevel(TNode<T>* r, int l, int level)
		{
			if(r==nullptr)
			{
				return 0;
			}
			int count=0;
			if(r->left!=nullptr || r->right!=nullptr)
			{
				level++;
				if(level ==l)
				{
					if(r->left!=nullptr)
					{
						count+=1;
					}
					if(r->right!=nullptr)
					{
						count+=1;
					}
				}
			}
			return count+countNodesAtLevel(r->left, l, level+1)+countNodesAtLevel(r->right, l, level+1);
		}
		int countNodesAtLevel(int L)
		{
			countNodesAtLevel(root, L, 0);
		}
		void getMirrorImage(TNode<T>*r, TNode<T>* n)
		{
			if(r==nullptr)
			{
				return;
			}
			clone(r->right, n->left);
			clone(r->left, n->right);
			getMirrorImage(r->left, n->right);
			getMirrorImage(r->right, n->left);
			return;
		}
		BinaryTreeLL<T> getMirrorImage()
		{
			BinaryTreeLL<T> n;
			getMirrorImage(root, n.root);
			return n;
		}
		bool isCompleteBinaryTree(TNode<T>* r)
		{
			if(r==nullptr)
			{
				return true;
			}
			if(r->left == nullptr && r->right==nullptr)
			{
				return true;
			}
			if(r->left !=nullptr && r->right == nullptr)
			{
				return true;
			}
			return false;
			return isCompleteBinaryTree(r->left);
			return isCompleteBinaryTree(r->right);
		}
		bool isCompleteBinaryTree()
		{
			isCompleteBinaryTree(root);
		}
		~BinaryTreeLL()
		{
		    deleteSubtree(root);
		    root = nullptr;
		}
};
#endif
