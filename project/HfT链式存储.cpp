#include <iostream>
#include <algorithm>
#include <string>
#include <deque>

using namespace std;

const int N = 1e9;
string target, hTarget;
int f[30]{0};
string hf[30];

struct node{
	int data;
	int value;
	node *left = NULL;
	node *right = NULL;
	node *parent = NULL;
};
deque<node*>nd;


void dfs(node *hft, string code)
{
	if (hft->data != -1)
	{
		hf[hft->data] = code;
		return;
	}
	
	dfs(hft->left, code + "1");
	dfs(hft->right, code + "0");
	return;
}
int main ()
{
	cout << "enter the target string" << endl;
	cin >> target;
	
	for (int i = 0; i < (int)target.length(); i ++) {
		f[target[i] - 'a'] ++;
	}
	for (int i = 0; i < 26; i ++) {
		nd.push_back(new node({i,f[i]}));
		cout << i << " : " << f[i] << endl;
	}
	sort(nd.begin(),nd.end(),[&](node *a, node *b){
		return a->value < b->value;
	});
//	for (auto i : nd)
//		cout << i->data << " : " << i->value << endl;
	while (nd.size() > 1)
	{
		node *temp1 = nd.front();
		nd.pop_front();
		node *temp2 = nd.front();
		nd.pop_front();
		
		node *temp3 = new node{-1, temp1->value + temp2->value, temp1, temp2, NULL};
		temp1->parent = temp3;
		temp2->parent = temp3;
//		cout << "new node by " << temp1->data << " and " << temp2->data << " be constructed" << endl;
		
		size_t i = 0;
		while (i < nd.size() && nd[i]->value < temp3->value) {
			i ++;
		}
//		cout << "set new node at " << i << " place" << endl;
		nd.insert(nd.begin() + i, temp3);
//		cout << "now have " << nd.size() << " node" << endl;
	}
	node *root = nd.front();
	nd.pop_front();
	dfs(root, "");
	for (int i = 0; i < 26; i ++) {
		cout << (char)(i + 'a') << ": " << hf[i] << endl;
	}
//	cout << root << endl;
	for (size_t i = 0; i < target.size(); i ++)
	{
		hTarget += hf[target[i] - 'a'];
	}
	cout << "after haffman coding..." << endl << hTarget << endl;
	delete(root);
	return 0;
}
