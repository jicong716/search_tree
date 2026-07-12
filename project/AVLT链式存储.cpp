#include <iostream>
#include <cmath>
#include <deque>
using namespace std;

extern struct node *NIL;
struct node {
	int val;
	int bf = -1;
	int dep = 0;
	node *left = NIL;
	node *right = NIL;
	node *parent = NIL;
};
node *NIL = new node;

void balance(node *&avlt)
{
	node *i = avlt;
	int mode = 0;
	if (i->parent == NIL) { //根节点
		mode = 0;
	}
	else {
		if (i == i->parent->left) { //为父节点的左孩子
			mode = 1;
		}
		else {
			mode = 2; //为父节点的右孩子
		}
	}
	if (i->bf > 1)
	{
		if (i->left->bf > 0)
		{
			cout << "test : ll " << endl;
			if (mode == 0) {
				cout << "test : root change from " << avlt->val << " to " << avlt->left->val << endl;
				avlt = avlt->left;
			}
			node *p = i->left;
			node *temp = i->parent;
			
			i->left = p->right;
			if (p->right != NIL) p->right->parent = i;
			
			p->right = i;
			i->parent = p;
			
			p->parent = temp;
			if (mode == 1) temp->left = p;
			else if (mode == 2) temp->right = p;
		}
		else
		{
			cout << "text : lr " << endl;
			if (mode == 0) {
				cout << "test : root change from " << avlt->val << " to " << avlt->left->right->val << endl;
				avlt = avlt->left->right;
			}
			node *p = i->left;
			node *q = p->right;
			
			q->parent = i;
			i->left = q;
			
			p->right = q->left;
			if (q->left != NIL) q->left->parent = p;
			
			p->parent = q;
			q->left = p;
			
			q->parent = i->parent;
			if (mode == 1) i->parent->left = q;
			else if (mode == 2) i->parent->right = q;
			
			i->left = q->right;
			if (q->right != NIL) q->right->parent = i;
			
			i->parent = q;
			q->right = i;
		}
	}
	else
	{
		if (i->right->bf < 0)
		{
			cout << "text : rr " << endl;
			if (mode == 0) {
				cout << "test : root change from " << avlt->val << " to " << avlt->right->val << endl;
				avlt = avlt->right;
			}
			node *p = i->right;
			node *temp = i->parent;
			
			i->right = p->left;
			if (p->left != NIL) p->left->parent = i;
			
			p->left = i;
			i->parent = p;
			
			p->parent = temp;
			if (mode == 1) temp->left = p;
			else if (mode == 2) temp->right = p;
		}
		else
		{
			cout << "text : rl " << endl;
			if (mode == 0) {
				cout << "test : root change from " << avlt->val << " to " << avlt->right->left->val << endl;
				avlt = avlt->right->left;
			}
			node *p = i->right;
			node *q = p->left;
			
			q->parent = i;
			i->right = q;
			
			p->left = q->right;
			if (q->right != NIL) q->right->parent = p;
			
			p->parent = q;
			q->right = p;
			
			q->parent = i->parent;
			if (mode == 1) i->parent->left = q;
			else if (mode == 2) i->parent->right = q;
			
			i->right = p->left;
			if (p->left != NIL) p->left->parent = i;
			
			i->parent = q;
			q->left = i;
		}
	}
	return;
}
void info(node *&avlt)
{
	cout << "value: " << avlt->val << endl
		 << "depth: " << avlt->dep << endl
		 << "balance factor: " << avlt->bf << endl;
	if (avlt->parent != NIL) cout << "parent: " << avlt->parent->val << endl;
	else cout << "is root" << endl;
	if (avlt->left != NIL) cout << "left: " << avlt->left->val << endl;
	else cout << "is left leaf" << endl;
	if (avlt->right != NIL) cout << "right: " << avlt->right->val << endl;
	else cout << "is right leaf" << endl;
	cout << endl;
}
int setDepth(node *&avlt)
{
	if (avlt == NIL) return 0;
	avlt->dep = max(setDepth(avlt->left), setDepth(avlt->right)) + 1;
	return avlt->dep;
}
void setBf(node *&avlt)
{
	if (avlt == NIL) return;
	avlt->bf = avlt->left->dep - avlt->right->dep;
	setBf(avlt->left);
	setBf(avlt->right);
	return;
}
void check(node *&avlt)
{
	setDepth(avlt);
	setBf(avlt);
	deque<node*>u = {avlt};
	node *temp = NULL;
	while(!u.empty()) {
		node *&i = u.front();
		if (i->left != NIL) u.push_back(i->left);
		if (i->right != NIL) u.push_back(i->right);
		if (abs(i->bf) >= 2) temp = i;
		u.pop_front();
	}
	if (temp == avlt)
	{
		cout << "found a not balance node, balance it and check again, value is " << temp->val << endl;
		balance(avlt);
		check(avlt);
	}
	else if (temp != NULL) {
		cout << "found a not balance node, balance it and check again, value is " << temp->val << endl;
		balance(temp);
		check(avlt);
	}
	return;
}
void dfs(node *&avlt, int mode)
{
	if (avlt == NIL) return;
	if (mode == 1) {
		info(avlt);
	}
	dfs(avlt->left, mode);
	if (mode == 2) {
		info(avlt);
	}
	dfs(avlt->right, mode);
	if (mode == 3) {
		info(avlt);
	}
	return;
}
void insert (node *&avlt, int value)
{
	if (avlt == NIL) {
		avlt = new node{value, 0, 1};
		cout << "create root " << value << endl;
		return;
	}
	node *temp = avlt;
	while (1)
	{
		if (value < temp->val) {
			if (temp->left == NIL) {
				temp->left = new node{value};
				temp->left->parent = temp;
				check(avlt);
				cout << "insert " << value << endl;
				return;
			}
			else {
				temp = temp->left;
			}
		}
		else if (value > temp->val) {
			if (temp->right == NIL) {
				temp->right = new node{value};
				temp->right->parent = temp;
				check(avlt);
				cout << "insert " << value << endl;
				return;
			}
			else {
				temp = temp->right;
			}
		}
		else {
			cout << value << " has been exist" << endl;
			return;
		}
	}
}
node *search (node *&avlt, int value)
{
	if (avlt == NULL || avlt->val == value) return avlt;
	if (avlt->val > value) return search(avlt->left, value);
	else return search(avlt->right, value);
}
void erase (node *&avlt, node *&p)
{
	if (p->left == NIL && p->right == NIL) {
		if (p == avlt) avlt = NIL;
		else {
			if (p == p->parent->left) p->parent->left = NIL;
			else p->parent->right = NIL;
		}
		delete(p);
	}
	else if (p->left == NIL && p->right != NIL) {
		if (p == avlt) avlt = p->right;
		else {
			if (p == p->parent->left) {
				p->parent->left = p->right;
				p->right->parent = p->parent;
			}
			else {
				p->parent->right = p->right;
				p->right->parent = p->parent;
			}
		}
		delete(p);
	}
	else if (p->left != NIL && p->right == NIL) {
		if (p == avlt) avlt = p->left;
		else {
			if (p == p->parent->left) {
				p->parent->left = p->left;
				p->left->parent = p->parent;
			}
			else {
				p->parent->right = p->left;
				p->left->parent = p->parent;
			}
		}
		delete(p);
	}
	else {
		node *q = p->right;
		while(q->left != NIL) {
			q = q->left;
		}
		p->val = q->val;
		erase(avlt, q);
	}
	check(avlt);
	return;
}
int main ()
{
	node *avlt = NIL;
	while(1)
	{
		int opt, value;
		node *p = NIL;
		cout << "input the opt:" << endl
			 << "1: insert" << endl
			 << "2: delete" << endl
			 << "3: dfs" << endl
			 << "4: search" << endl
			 << "else: quit" << endl;
		cin >> opt;
		switch(opt) {
		case 1: {
			cout << "input the num of digits to insert" << endl;
			int num; cin >> num;
			cout << "input the digits one by one" << endl;
			while (num --) {
				cin >> value;
				insert(avlt, value);
			}
			break;
		}
		case 2: {
			cout << "input the delete value" << endl;
			cin >> value;
			p = search(avlt, value);
			erase(avlt, p);
			break;
		}
		case 3: {
			cout << "input the mode of dfs" << endl
				 << "1: pre" << endl
				 << "2: mid" << endl
				 << "3: sub" << endl;
			cin >> value;
			dfs(avlt, value);
			break;
		}
		case 4: {
			cout << "input the finding value" << endl;
			cin >> value;
			node *i = search(avlt, value);
			if (i != NULL) {
				info(i);
			}
			else {
				cout << "NOT FOUND" << endl;
			}
			break;
		}
		default:
			goto ending;
		}
		cout << endl;
	}
	ending:
		return 0;
}
