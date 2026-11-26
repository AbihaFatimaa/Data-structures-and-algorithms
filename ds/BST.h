# ifndef BST_H
# define BST_H
# include <iostream>
# include "Queue.h"
# include <string>
# include "TNode.h"
using namespace std;
template <class T>
class BST
{
	private:
		TNode<T>* root;
	public:
		BST()
		{
			root = nullptr;
		}
		void insert(T key)
		{
			if(!root)
			{
				root = new TNode<T>(key);
				return;
			}
			TNode<T>* curr = root;
			TNode<T>* p = nullptr;
			while(curr!=nullptr)
			{
				if(key<curr->info)
				{
					p=curr;
					curr = curr->left;
				}
				else
				{
					p=curr;
					curr = curr->right;
				}
			}
			if(p->info>key)
			{
				p->left = new TNode<T> (key);
			}
			else
			{
				p->right = new TNode<T>(key);
			}
		}
		TNode<T>* search(int key)
		{
			if(!root)
			{
				return nullptr;
			}
			TNode<T>* curr = root;
			while(curr!=nullptr)
			{
				if(curr->info==key)
				{
					return curr;
				}
				if(curr->info<key)
				{
					curr = curr->right;
				}
				else
				{
					curr = curr->left;
				}
			}
			return curr;
		}
		
		TNode<T>* findMin(TNode<T>*r)
		{
			if(!r)
			{
				return nullptr;
			}
			TNode<T>*curr = r;
			while(curr->left!=nullptr)
			{
				curr = curr->left;
			}
			return curr;
		}
		TNode<T>* findMin()
		{
			return findMin(root);
		}
		TNode<T>* findMax()
		{
			if(!root)
			{
				return nullptr;
			}
			TNode<T>*curr = root;
			while(curr->right!=nullptr)
			{
				curr = curr->right;
			}
			return curr;
		}
		void remove(TNode<T>*r)
		{
			if(r==nullptr)
			{
				return;
			}
			remove(r->left);
			remove(r->right);
			delete r;
		}
		~BST()
		{
			remove(root);
			root = nullptr;
		}
		void inOrder(TNode<T>*r)
		{
			
			if(!r)
			{
				return;
			}
			inOrder(r->left);
			cout<<r->info<<" ";
			inOrder(r->right);
		}
		void inOrder()
		{
			inOrder(root);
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
		TNode<T>* removeNode(TNode<T>* r, T v)
{
    if(r == nullptr)
    {
        return nullptr;
    }

    if(v < r->info)
    {
        r->left = removeNode(r->left, v);
    }
    else if(v > r->info)
    {
        r->right = removeNode(r->right, v);
    }
    else
    {
        if(r->left == nullptr && r->right == nullptr)
        {
            delete r;
            return nullptr;
        }
        else if(r->left == nullptr)
        {
            TNode<T>* t = r->right;
            delete r;
            return t;
        }
        else if(r->right == nullptr)
        {
            TNode<T>* t = r->left;
            delete r;
            return t;
        }
        else
        {
            TNode<T>* t = findMin(r->right);

            r->info = t->info;

            r->right = removeNode(r->right, t->info);
        }
    }

    return r; 
}
		
		void removeNode(T v)
		{
		    root = removeNode(root, v);
		}
		
		
				
		TNode<T>* buildTree(T pre[], T in[], int& preIndex, int start, int end, int n)
		{
		    if(start > end || preIndex >= n)
		    {
		        return nullptr;
		    }
		    TNode<T>* r = new TNode<T>(pre[preIndex]);
		    preIndex++;
		    int pos = start;
		    while(pos <= end && in[pos] != r->info)
		    {
		        pos++;
		    }
		    r->left = buildTree(pre, in, preIndex, start, pos-1, n);
		    r->right = buildTree(pre, in, preIndex, pos+1, end, n);
		    return r;
		}
		void buildFromPreIn(T pre[], T in[], int n)
		{
		    remove(root);
		    root = nullptr;
		
		    int preIndex = 0;
		
		    root = buildTree(pre, in, preIndex, 0, n-1, n);
		}
		TNode<T>* buildTree(T post[], T in[], int& postIndex, int start, int end)
		{
		    if(start > end)
		    {
		        return nullptr;
		    }
		    TNode<T>* r = new TNode<T>(post[postIndex]);
		    postIndex--;
		    int pos = start;
		    while(pos <= end && in[pos] != r->info)
		    {
		        pos++;
		    }		
		    r->right = buildTree(post, in, postIndex, pos+1, end);
		    r->left = buildTree(post, in, postIndex, start, pos-1);
		
		    return r;
		}
		void buildFromPostIn(T post[], T in[], int n)
		{
		    remove(root);
		    root = nullptr;
		
		    int postIndex = n-1;
		
		    root = buildTree(post, in, postIndex, 0, n-1);
		}
};

#endif