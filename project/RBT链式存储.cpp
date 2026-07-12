#include <iostream>

using namespace std;

extern struct node* NIL;
struct node {
	int val = -1;
	int clr = 1; //0black 1red
	
	node *prt = NIL;
	node *lcd = NIL;
	node *rcd = NIL;
	
	node (int val = -1, int clr = 1, node *prt = NIL, node *lcd = NIL, node *rcd = NIL): val(val), clr(clr), prt(prt), lcd(lcd), rcd(rcd) {}
};
node *NIL = new node(-1, 0);

node *adjust (node *&rbt, node *&p)
{
	if (p->prt == NIL) { //is root?
		p->clr = 0;
//		cout << "node is root, color set black, return" << endl;
		return rbt;
	}
	if (p->prt->clr == 0) { //prt is black?
//		cout << "prt is black, return" << endl;
		return rbt;
	}
	
//	cout << "\33[033mprt is red, start adjust\033[0m" << endl;
	node *unc = NIL, *pf = p->prt, *grd = pf->prt;
	if (p->prt == p->prt->prt->lcd) unc = p->prt->prt->rcd;
	else unc = p->prt->prt->lcd;
	if (unc->clr == 0) { //unc is black
		if (p == pf->lcd && pf == grd->lcd) { //ll
//			cout << "started ll adjust" << endl;
			if (grd->prt == NIL) rbt = pf;
			else if (grd == grd->prt->lcd) grd->prt->lcd = pf;
			else grd->prt->rcd = pf;
			pf->prt = grd->prt;
			if (pf->rcd != NIL) pf->rcd->prt = grd;
			grd->lcd = pf->rcd;
			pf->rcd = grd;
			grd->prt = pf;
			pf->clr = 1 - pf->clr;
			grd->clr = 1 - grd->clr;
		}
		else if (p == pf->rcd && pf == grd->rcd) { //rr
//			cout << "started rr adjust" << endl;
			if (grd->prt == NIL) rbt = pf;
			else if (grd == grd->prt->rcd) grd->prt->rcd = pf;
			else grd->prt->lcd = pf;
			pf->prt = grd->prt;
			if (pf->lcd != NIL) pf->lcd->prt = grd;
			grd->rcd = pf->lcd;
			pf->lcd = grd;
			grd->prt = pf;
			pf->clr = 1 - pf->clr;
			grd->clr = 1 - grd->clr;
		}
		else if (p == pf->rcd && pf == grd->lcd) { //lr
//			cout << "started lr adjust" << endl;
			if (p->lcd != NIL) p->lcd->prt = pf;
			pf->rcd = p->lcd;
			grd->lcd = p;
			p->prt = grd;
			p->lcd = pf;
			pf->prt = p;
			if (grd->prt == NIL) rbt = p;
			else if (grd == grd->prt->lcd) grd->prt->lcd = p;
			else grd->prt->rcd = p;
			p->prt = grd->prt;
			if (p->rcd != NIL) p->rcd->prt = grd;
			grd->lcd = p->rcd;
			p->rcd = grd;
			grd->prt = p;
			p->clr = 1 - p->clr;
			grd->clr = 1 - grd->clr;
		}
		else { // rl
//			cout << "started rl adjust" << endl;
			if (p->rcd != NIL) p->rcd->prt = pf;
			pf->lcd = p->rcd;
			grd->rcd = p;
			p->prt = grd;
			p->rcd = pf;
			pf->prt = p;
			if (grd->prt == NIL) rbt = p;
			else if (grd == grd->prt->lcd) grd->prt->lcd = p;
			else grd->prt->rcd = p;
			p->prt = grd->prt;
			if (p->lcd != NIL) p->lcd->prt = grd;
			grd->rcd = p->lcd;
			p->lcd = grd;
			grd->prt = p;
			p->clr = 1 - p->clr;
			grd->clr = 1 - grd->clr;
		}
	}
	else
	{ //unc is red
		pf->clr = 1 - pf->clr;
		grd->clr = 1 - grd->clr;
		unc->clr = 1 - unc->clr;
		adjust (rbt, grd);
	}
//	cout << "adjustment complete" << endl;
	return rbt;
}
void info(node *&rbt)
{
	if (rbt->clr == 1) cout << "\033[031m";
	cout << "value: " << rbt->val << endl;
	if (rbt->prt != NIL) cout << "parent: " << rbt->prt->val << endl;
	else cout << "is root" << endl;
	if (rbt->lcd != NIL) cout << "left: " << rbt->lcd->val << endl;
	else cout << "is left leaf" << endl;
	if (rbt->rcd != NIL) cout << "right: " << rbt->rcd->val << endl;
	else cout << "is right leaf" << endl;
	cout << "\033[0m" << endl;
}
void dfs(node *&rbt, int mode)
{
	if (rbt == NIL) return;
	if (mode == 0) {
		info(rbt);
	}
	dfs(rbt->lcd, mode);
	if (mode == 1) {
		info(rbt);
	}
	dfs(rbt->rcd, mode);
	if (mode == 2) {
		info(rbt);
	}
	return;
}
node *insert (node *&rbt, int &value)
{
	if (rbt == NIL) {
		rbt = new node(value, 0);
//		cout << "\033[33mroot created, prepare adjustment\033[0m" << endl;
		adjust(rbt, rbt);
		return rbt;
	}
	node *p = rbt, *pf = NIL;
	while (p != NIL) {
		pf = p;
		if (value == p->val) {
//			cout << "\033[031mthe value has been exist\033[0m" << endl;
			return rbt;
		}
		else if (value > p->val) {
			p = p->rcd;
		}
		else {
			p = p->lcd;
		}
	}
	p = new node(value, 1, pf);
	if (value > pf->val) pf->rcd = p;
	else pf->lcd = p;
//	cout << "\033[33mnode created, prepare adjustment\033[0m" << endl;
	adjust(rbt, p);
	return rbt;
}
node *search (node *&rbt, int value)
{
	if (rbt == NIL || rbt->val == value) return rbt;
	if (rbt->val > value) return search(rbt->lcd, value);
	else return search(rbt->rcd, value);
}
node *db_adjust (node *&rbt, node *&p)
{
	if (p->prt == NIL || p->clr == 1) {
		p->clr = 0;
		return rbt;
	}
	node *pp = p->prt, *sbl;
	if (p == pp->lcd) sbl = pp->rcd;
	else sbl = pp->lcd;
	if (sbl->clr == 0) { //兄弟节点为黑
		if (sbl->clr == 0) {
			if (sbl->lcd->clr == 0 && sbl->rcd->clr == 0) { //兄弟俩孩全黑，变红，db上移
				sbl->clr = 1;
				db_adjust(rbt, pp);
			}
			else { //兄弟至少有一红孩，erase调整
				node *r;
				if (p == pp->rcd && sbl->lcd != NIL) { //ll
					r = sbl->lcd;
					r->clr = sbl->clr;
					sbl->clr = pp->clr;
					pp->clr = 0;
					
					sbl->prt = pp->prt;
					if (pp->prt == NIL) rbt = sbl;
					else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
					else pp->prt->rcd = sbl;
					pp->lcd = sbl->rcd;
					if (sbl->rcd != NIL) sbl->rcd->prt = pp;
					pp->prt = sbl;
					sbl->rcd = pp;
				}
				else if (p == pp->lcd && sbl->rcd != NIL) { //rr
					r = sbl->lcd;
					r->clr = sbl->clr;
					sbl->clr = pp->clr;
					pp->clr = 0;
					
					sbl->prt = pp->prt;
					if (pp->prt == NIL) rbt = sbl;
					else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
					else pp->prt->rcd = sbl;
					pp->rcd = sbl->lcd;
					sbl->lcd->prt = pp;
					pp->prt = sbl;
					sbl->lcd = pp;
				}
				else if (p == pp->rcd && sbl->rcd != NIL) { //ls
					r = sbl->rcd;
					r->clr = pp->clr;
					pp->clr = 0;
					
					r->prt = pp;
					pp->lcd = r;
					sbl->rcd = r->lcd;
					if (r->lcd != NIL) r->lcd->prt = sbl;
					r->lcd = sbl;
					sbl->prt = r;
					
					r->prt = pp->prt;
					if (pp->prt == NIL) rbt = r;
					else if (pp == pp->prt->lcd) pp->prt->lcd = r;
					else pp->prt->rcd = r;
					pp->lcd = r->rcd;
					if (r->rcd != NIL) r->rcd->prt = pp;
					r->rcd = pp;
					pp->prt = r;
				}
				else if (p == pp->lcd && sbl->lcd != NIL) { //rl
					r = sbl->lcd;
					r->clr = pp->clr;
					pp->clr = 0;
					
					r->prt = pp;
					pp->rcd = r;
					sbl->lcd = r->rcd;
					if (r->rcd != NIL) r->rcd->prt = sbl;
					r->rcd = sbl;
					sbl->prt = r;
					
					r->prt = pp->prt;
					if (pp->prt == NIL) rbt = r;
					else if (pp == pp->prt->lcd) pp->prt->lcd = r;
					else pp->prt->rcd = r;
					pp->rcd = r->lcd;
					if (r->lcd != NIL) r->lcd->prt = pp;
					pp->prt = r;
					r->lcd = pp;
				}
				return rbt;
			}
		}
	}
	else {
		int temp_clr = sbl->clr;
		sbl->clr = pp->clr;
		pp->clr = temp_clr;
		
		if (sbl == pp->lcd) {
			sbl->prt = pp->prt;
			if (pp->prt == NIL) rbt = sbl;
			else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
			else pp->prt->rcd = sbl;
			pp->rcd = sbl->lcd;
			if (pp->rcd != NIL) pp->rcd->prt = pp;
			pp->prt = sbl;
			sbl->lcd = pp;
		}
		else {
			sbl->prt = pp->prt;
			if (pp->prt == NIL) rbt = sbl;
			else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
			else pp->prt->rcd = sbl;
			pp->lcd = sbl->rcd;
			if (pp->lcd != NIL) pp->lcd->prt = pp;
			pp->prt = sbl;
			sbl->rcd = pp;
		}
		db_adjust(rbt, p);
	}
	return rbt;
}
node *erase (node *&rbt, node *&p)
{
	if (p == NIL) {
		cout << "the value is illegal" << endl;
		return rbt;
	}
	
	if (p->lcd == NIL && p->rcd != NIL) {
		node *temp = p->rcd;
		p->val = temp->val;
		p->clr = 1;
		p->lcd = NIL;
		p->rcd = NIL;
		delete(temp);
	}
	else if (p->rcd == NIL && p->lcd != NIL) {
		node *temp = p->lcd;
		p->val = temp->val;
		p->clr = 1;
		p->lcd = NIL;
		p->rcd = NIL;
		delete(temp);
	}
	else if (p->lcd == NIL && p->rcd == NIL && p->clr == 1) { //deletion没有孩子且红
		if (p->prt == NIL) rbt = NIL;
		else if (p == p->prt->lcd) p->prt->lcd = NIL;
		else p->prt->rcd = NIL;
		delete(p);
	}
	else if (p->lcd == NIL && p->rcd == NIL && p->clr == 0) { //deletion没有孩子且黑
		node *pp = p->prt, *sbl, *r;
		if (pp == NIL) sbl = NIL;
		else if (p == pp->lcd) sbl = p->prt->rcd;
		else sbl = pp->lcd;
		if (sbl->clr == 0) { //兄弟节点为黑
			if (sbl->lcd->clr == 1 || sbl->rcd->clr == 1) { //至少一个红孩
				if (p == pp->rcd && sbl->lcd != NIL) { //ll
					r = sbl->lcd;
					r->clr = sbl->clr;
					sbl->clr = pp->clr;
					pp->clr = 0;
					
					sbl->prt = pp->prt;
					if (pp->prt == NIL) rbt = sbl;
					else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
					else pp->prt->rcd = sbl;
					pp->lcd = sbl->rcd;
					if (sbl->rcd != NIL) sbl->rcd->prt = pp;
					pp->prt = sbl;
					sbl->rcd = pp;
					
					pp->rcd = NIL;
					delete(p);
				}
				else if (p == pp->lcd && sbl->rcd != NIL) { //rr
					r = sbl->lcd;
					r->clr = sbl->clr;
					sbl->clr = pp->clr;
					pp->clr = 0;
					
					sbl->prt = pp->prt;
					if (pp->prt == NIL) rbt = sbl;
					else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
					else pp->prt->rcd = sbl;
					pp->rcd = sbl->lcd;
					sbl->lcd->prt = pp;
					pp->prt = sbl;
					sbl->lcd = pp;
					
					pp->rcd = NIL;
					delete(p);
				}
				else if (p == pp->rcd && sbl->rcd != NIL) { //ls
					r = sbl->rcd;
					r->clr = pp->clr;
					pp->clr = 0;
					
					r->prt = pp;
					pp->lcd = r;
					sbl->rcd = r->lcd;
					if (r->lcd != NIL) r->lcd->prt = sbl;
					r->lcd = sbl;
					sbl->prt = r;
					
					r->prt = pp->prt;
					if (pp->prt == NIL) rbt = r;
					else if (pp == pp->prt->lcd) pp->prt->lcd = r;
					else pp->prt->rcd = r;
					pp->lcd = r->rcd;
					if (r->rcd != NIL) r->rcd->prt = pp;
					r->rcd = pp;
					pp->prt = r;
					
					pp->rcd = NIL;
					delete(p);
				}
				else if (p == pp->lcd && sbl->lcd != NIL) { //rl
					r = sbl->lcd;
					r->clr = pp->clr;
					pp->clr = 0;
					
					r->prt = pp;
					pp->rcd = r;
					sbl->lcd = r->rcd;
					if (r->rcd != NIL) r->rcd->prt = sbl;
					r->rcd = sbl;
					sbl->prt = r;
					
					r->prt = pp->prt;
					if (pp->prt == NIL) rbt = r;
					else if (pp == pp->prt->lcd) pp->prt->lcd = r;
					else pp->prt->rcd = r;
					pp->rcd = r->lcd;
					if (r->lcd != NIL) r->lcd->prt = pp;
					pp->prt = r;
					r->lcd = pp;
					
					
					pp->lcd = NIL;
					delete(p);
				}
			}
			else { //兄弟所有孩子为黑
				sbl->clr = 1;
				db_adjust(rbt, pp);
				
				if (p == p->prt->lcd) p->prt->lcd = NIL;
				else p->prt->rcd = NIL;
				delete(p);
			}
		}
		else { //兄弟节点为红
			int temp_clr = sbl->clr;
			sbl->clr = pp->clr;
			pp->clr = temp_clr;
			
			if (sbl == pp->lcd) {
				sbl->prt = pp->prt;
				if (pp->prt == NIL) rbt = sbl;
				else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
				else pp->prt->rcd = sbl;
				pp->rcd = sbl->lcd;
				if (pp->rcd != NIL) pp->rcd->prt = pp;
				pp->prt = sbl;
				sbl->lcd = pp;
			}
			else {
				sbl->prt = pp->prt;
				if (pp->prt == NIL) rbt = sbl;
				else if (pp == pp->prt->lcd) pp->prt->lcd = sbl;
				else pp->prt->rcd = sbl;
				pp->lcd = sbl->rcd;
				if (pp->lcd != NIL) pp->lcd->prt = pp;
				pp->prt = sbl;
				sbl->rcd = pp;
			}
			db_adjust(rbt, p);
			if (p == p->prt->lcd) p->prt->lcd = NIL;
			else p->prt->rcd = NIL;
			delete(p);
		}
	}
	else { //deletion为树中一般节点
		node *dir_sub = p->rcd;
		while (dir_sub->lcd != NIL) dir_sub = dir_sub->lcd;
		p->val = dir_sub->val;
		erase(rbt, dir_sub);
	}
	return rbt;
}

int main ()
{
	node *rbt = NIL;
	cout << "input the num of element" << endl;
	int n; cin >> n;
	cout << "input the value one by one" << endl;
	while (n --) {
		int temp; cin >> temp;
		insert(rbt, temp);
	}
	while (1) {
		cout << "now started operate" << endl
			 << "1: insert" << endl
			 << "2: dfs" << endl
			 << "3: search" << endl
			 << "4: erase" << endl
			 << "others: quit" << endl;
		int opt, temp; cin >> opt;
		node *i;
		switch (opt) {
		case 1:
			cout << "input a new element" << endl;
			cin >> temp;
			insert(rbt, temp);
			break;
		case 2:
			cout << "input how to get info by dfs" << endl
				 << "0 pre" << endl
				 << "1 mid" << endl
				 << "2 sub" << endl;
			cin >> temp;
			dfs(rbt, temp);
			break;
		case 3:
		{
			cout << "input the searched element" << endl;
			cin >> temp;
			i = search(rbt, temp);
			if (i != NIL) info(i);
			else cout << "NOT FOUND" << endl;
			break;
		}
		case 4:
			cout << "input the erased element" << endl;
			cin >> temp;
			i = search(rbt, temp);
			erase(rbt, i);
			break;
		default:
			cout << "==================================" << endl;
			goto ending;
		}
	}
	ending:
	return 0;
}
