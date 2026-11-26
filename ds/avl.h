#ifndef AVL_H
#define AVL_H
# include <iostream>
# include <string>
using namespace std;
template<class t>
class anode
{
	public:
		t data;
	    anode<t>* left;
	    anode<t>* right;
	    int height;
	    anode(t value)
	    {
	    	left = nullptr;
	    	right = nullptr;
	    	data = value;
	    	height = 0;
		}
};
template <class t>
class AVL{
	private:
		anode<t>* root;
		int getHeight(anode<t>* a)
		{
			if(a == nullptr)
			{
				return -1;
				}	
			return a->height;
		}
		int getBalance(anode<t>* b)
		{
			if(b==nullptr)
			{
				return 0;
			}
			return getHeight(b->left)-getHeight(b->right);
		}
		void update_height(anode<t>* b)
		{
			int lh = getHeight(b->left);
			int rh = getHeight(b->right);
			if(lh>rh)
			{
				b->height = lh+1;
			}
			else
			{
				b->height = rh+1;
			}
		}
		anode<t>* rotateRight(anode<t>* b)
		{
			anode<t>* curr = b->left;
			b->left = curr->right;
			curr->right = b;
			update_height(b);
			update_height(curr);
			return curr;
		}
		anode<t>* rotateLeft(anode<t>* b)
		{
			anode<t>* curr = b->right;
			b->right = curr->left;
			curr->left = b;
			update_height(b);
			update_height(curr);
			return curr;
		}
		anode<t>* rebalance(anode<t>* b)
		{
			if(b==nullptr)return nullptr;
			update_height(b);
			int bf = getBalance(b);
			if(bf>1)
			{
				int lbf = getBalance(b->left);
				if(lbf<0)
				{
					b->left = rotateLeft(b->left);
				}
				b = rotateRight(b);
			}
			else if(bf<-1)
			{
				int rbf = getBalance(b->right);
				if(rbf>0)
				{
					b->right = rotateRight(b->right);
				}
				b = rotateLeft(b);
			}
			return b;
		}
		anode<t>* insert(anode<t>* b, t v)
		{
			if(b==nullptr)
			{
				return new anode<t>(v);
			}
			if(v<b->data)
			{
				b->left = insert(b->left, v);
			}
			else if(v>b->data)
			{
				b->right = insert(b->right, v);
			}
			else{
				return b;
			}
			return rebalance(b);
		}
		anode<t>* findMinNode(anode<t>* b)
	    {
	        if (b == nullptr || b->left == nullptr)
	            return b;
	
	        return findMinNode(b->left);
	    }
	    anode<t>* remove(anode<t>* b, t value)
	    {
	        if (b == nullptr)
	            return nullptr;
	
	        if (value < b->data)
	            b->left = remove(b->left, value);
	
	        else if (value > b->data)
	            b->right = remove(b->right, value);
	
	        else
	        {
	            if (b->left == nullptr)
	            {
	                anode<t>* temp = b->right;
	                delete b;
	                return temp;
	            }
	            else if (b->right == nullptr)
	            {
	                anode<t>* temp = b->left;
	                delete b;
	                return temp;
	            }
	            anode<t>* successor = findMinNode(b->right);
	
	            b->data = successor->data;
	
	            b->right = remove(b->right, successor->data);
	        }
	        return rebalance(b);
	    }
	    bool search(anode<t>* b, t value)
	    {
	        if (b == nullptr)
	            return false;
	        if (b->data == value)
	            return true;
	        if (value < b->data)
	            return search(b->left, value);
	        return search(b->right, value);
	    }
	    void inorder(anode<t>* b)
	    {
	        if (b == nullptr)
	            return;
	
	        inorder(b->left);
	        cout << b->data << " ";
	        inorder(b->right);
	    }
	    void preorder(anode<t>* b)
	    {
	        if (b == nullptr)
	            return;
	
	        cout << b->data << " ";
	        preorder(b->left);
	        preorder(b->right);
	    }
	
	    void postorder(anode<t>* b)
	    {
	        if (b == nullptr)
	            return;
	
	        postorder(b->left);
	        postorder(b->right);
	        cout << b->data << " ";
	    }
	    void destroy(anode<t>* b)
	    {
	        if (b == nullptr)
	            return;
	        destroy(b->left);
	        destroy(b->right);
	
	        delete b;
	    }
	public:
		AVL()
		{
			root = nullptr;
		}
		~AVL()
		{
			destroy(root);
			root = nullptr;
		}
		void insert(t v)
		{
			root = insert(root, v);
		}
		void remove(t v)
		{
			root = remove(root, v);
		}
		bool search(t v)
		{
			return search(root, v);
		}
		int getHeight()
		{
			return getHeight(root);
		}
		int getBalance()
		{
			return getBalance(root);
		}
		void inorder()
		{
			inorder(root);
			cout<<"\n";
		}
		void preOrder()
		{
			preorder(root);
			cout<<endl;
		}
		void postOrder()
		{
			postorder(root);
			cout<<endl;
		}
};
#endif
