#include<iostream>
#include<assert.h>
#include<vector>
#include<stdbool.h>

using std::cout;
using std::endl;

//底层数组实现
namespace lem 
{
    template <class T>
    class my_stack
    {
    public:
        my_stack() = default;//明确要求编译器生成默认构造函数
       void push(const T& x){ s1.push_back(x);};//数组尾相当于栈顶
       T &top() { return s1.back(); };
       const T& top() const {return s1.back();};
      const size_t size() const { return s1.size() ;};
       bool empty() const {return s1.empty();};
       void pop(){
        if(!s1.empty()) 
        s1.pop_back();
        else{
            printf("栈为空，无元素可删\n");
            return;
        }
    };

private:
     std::vector<T> s1;
    };
}