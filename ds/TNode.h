# ifndef TNode_H
# define TNode_H
# include <iostream>
# include <string>
using namespace std;
template <class T>
class TNode
{
	public:
		T info;
		TNode* left;
		TNode* right;
		TNode (T n)
		{
			info = n;
			left = nullptr;
			right = nullptr;
			}	
		TNode ()
		{
			left = nullptr;
			right = nullptr;
		}
};
#endif
