#include"MyList.h"

int main()
{
	lem::my_list<int> li = {1,2,3,4,5 };
	li.print();
	li.pop_back();
	li.print();
	li.push_front(1);
	li.push_front(0);
	li.push_front(2);
	li.push_front(4);
	li.print();
	li.pop_front();
	li.pop_front();
	li.pop_front();
	li.pop_front();
	li.print();
	return 0;
}