#include <iostream>
#include <algorithm>

using namespace std;
const int N = 1e5 + 5;

struct node {
	int val;
	node *l = NULL;
	node *r = NULL;
	node *parent = NULL;
}*root = NULL;

void insert(node *&bst, int val)
{
	if (bst == NULL) {
		bst = new node{val, NULL, NULL, NULL};
		cout << "the root is " << val << endl;
		return;
	}
	else if (bst->val == val) {
		cout << val << " have been exist" << endl;
		return;
	}
	else if (val < bst->val) {
		if (bst->l == NULL) {
			bst->l = new node{val, NULL, NULL, bst};
			cout << "insert " << val << endl;
			return;
		}
		else {
			insert(bst->l, val);
		}
	}
	else {
		if (bst->r == NULL) {
			bst->r = new node{val, NULL, NULL, bst};
			cout << "insert " << val << endl;
			return;
		}
		else {
			insert(bst->r, val);
		}
	}
	return;
}
void dfs(node *p, int mode) {
	if (p == NULL) return;
	
	if (mode == 1) cout << p->val << " ";
	dfs(p->l, mode);
	if (mode == 2) cout << p->val << " ";
	dfs(p->r, mode);
	if (mode == 3) cout << p->val << " ";
	return;
}
node *search(node *p, int value) {
	if (p == NULL || p->val == value) return p;
	
	if (p->val > value) return search(p->l, value);
	else return search(p->r, value);
}
void erase(node *&bst, int value) {
	node *p = search(bst, value);
	if (p == NULL) {
		cout << "NOT found the num" << endl;
		return;
	}
	
	if (p->parent == NULL) //根节点
	{
		if (p->l == NULL && p->r == NULL) //左右无孩子
		{
			bst = NULL;
			cout << "delete root " << value << " with no child" << endl << endl;
		}
		else if (p->l == NULL) //左无孩子
		{
			bst = p->r;
			p->r->parent = NULL;
			cout << "delete root " << value << " with right child" << endl << endl;
		}
		else if (p->r == NULL) //右无孩子
		{
			bst = p->l;
			p->l->parent = NULL;
			cout << "delete root " << value << " with left child" << endl << endl;
		}
		else //左右均有孩子
		{
			node *s = p->l;
			while (s->r != NULL)
				s = s->r;
			if (s->parent == p)
				s->parent->l = s->l;
			else
				s->parent->r = s->l;
			s->l = p->l;
			s->r = p->r;
			s->parent = NULL;
			bst = s;
			cout << "delete root " << value << " with two child" << endl << endl;
			cout << s->val << " now is root node" << endl;
		}
	}
	else //非根节点
	{
		if (p->l == NULL && p->r == NULL)
		{
			if (p->parent->val > value)
				p->parent->l = NULL;
			else
				p->parent->r = NULL;
			cout << "delete " << value << " with no child" << endl << endl;
		}
		else if (p->l == NULL)
		{
			if (p->parent->val > value)
			{
				p->parent->l = p->r;
				p->r->parent = p->parent;
			}
			else
			{
				p->parent->r = p->r;
				p->r->parent = p->parent;
			}
			cout << "delete " << value << " with right child" << endl << endl;
		}
		else if (p->r == NULL)
		{
			if (p->parent->val > value)
			{
				p->parent->l = p->l;
				p->l->parent = p->parent;
			}
			else
			{
				p->parent->r = p->l;
				p->l->parent = p->parent;
			}
			cout << "delete " << value << " with left child" << endl << endl;
		}
		else
		{
			node *s = p->l;
			while (s->r != NULL)
				s = s->r;
			if (s->parent == p)
				p->l = s->l;
			else
				s->parent->r = s->l;
			s->parent = p->parent;
			s->l = p->l;
			s->r = p->r;
			
			if (p->parent->val > value)
				p->parent->l = s;
			else
				p->parent->r = s;
			
			cout << "delete " << value << " with two child" << endl << endl;
		}
		p->parent = NULL;
		p->l = NULL;
		p->r = NULL;
		delete(p);
	}
	return;
}

int main ()
{
	cout << "cin the num of node" << endl;
	int n; cin >> n;
	cout << "cin the value" << endl;
	
	for (int i = 0; i < n; i ++)
	{
		int a; cin >> a;
		insert(root, a);
	}
	
	while (1)
	{
		int n, m;
		cout << endl << "cin the opt number" << endl;
		cout << "1 dfs" << endl
			 << "2 insert" << endl
			 << "3 search" << endl
			 << "4 delete" << endl
			 << "else break" << endl;
		cin >> n;
		
		switch (n) {
		case 1:
			cout << "cin the mode of dfs" << endl;
			cout << "1 pre" << endl
				 << "2 mid" << endl
				 << "3 sub" << endl;
			cin >> m;
			
			if (root == NULL) {
				cout << "there are no tree" << endl;
				break;
			}
			
			cout << "the out of dfs" << endl;
			dfs(root, m);
			cout << endl;
			break;
			
		case 2:
			cout << "cin the num" << endl;
			cin >> m;
			insert(root, m);
			break;
			
		case 3:
			cout << "cin the searching num" << endl;
			cin >> m;
			if (search(root, m)) {
				cout << "FOUND " << m << endl;
			}
			else {
				cout << "NOT FOUND " << m <<  endl;
			}
			break;
			
		case 4:
			cout << "cin the erased num" << endl;
			cin >> m;
			erase(root, m);
			break;
			
		default:
			n = 0;
			break;
		}
		if (!n) break;
	}
	delete(root);
	return 0;
}
