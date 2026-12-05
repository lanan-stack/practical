#include"MyStack.h"

int main()
{
    lem::my_stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    s.push(4);
    cout<<s.top()<<endl;
    s.pop();
    cout<<s.top()<<endl;
    s.pop();
    cout<<"元素个数为:"<<s.size()<<endl;
    cout<<s.top()<<endl;
    s.pop();
    cout << "元素个数为:"<<s.size()<<endl;

    cout << s.top() << endl;
    s.pop();
    s.pop();

    return 0;
}