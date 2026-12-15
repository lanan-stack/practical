#pragma once
#include<iostream>
#include<assert.h>
#include<initializer_list>

using std::cout;
using std::endl;

//放函数声明

namespace lem
{
	//结点
	template<class T>
	 struct list_node
	{
		T _val;
		list_node<T>* _next;
		list_node<T>* _prev;

		//T()调用类型T的默认构造函数创建一个临时对象给默认值
		list_node(const T& val = T())
		:_val(val)
		,_next(nullptr)
		,_prev(nullptr)
		{

		}

	};



	 //迭代器
	 template<class T,class ref,class ptr>
	 struct _list_iterator
	 {
		 typedef list_node<T> node;
		 //const node* _node;这里的const限制指针指向的内容，而operator*返回是T&，权限放大，绕不过去，报错
		  node* _node;
		 typedef _list_iterator<T, ref, ptr> self;

		 //_list_iterator(const node* node)，同上，node必须为node*，所以这里的构造函数也要去掉
		 _list_iterator( node* node)
			 :_node(node)
		 {

		 }

		 //T&
		  ref operator*()
		 {
			 return _node->_val;
		 }

		 //T*
		 ptr operator->()
		 {
			 return &_node->_val;
		 }

		 //前置++
		 //对象的引用
		 self& operator++()
		 {
			 _node = _node->_next;
			 return *this;//返回对象本身
		 }

		 //后置++
		 self operator++(int)
		 {
			 //局部对象不可用引用
			 self temp = *this;//*this整个迭代器对象
			 _node = _node->_next;
			 return temp;
		 }

		 //前置--
		 self& operator--()
		 {
			 _node = _node->_prev;
			 return *this;
		 }

		 //后置--
		 self operator--(int)
		 {
			 self temp = *this;
			 _node = _node->_prev;
			 return temp;
		 }

		 //bool是关键字
		 bool operator==(const self& it) const
		 {
			 //比较节点地址
			 return _node == it._node;
		 }

		 bool operator!=(const self& it) const
		 {
			 //比较节点地址
			 return _node != it._node;
		 }

		 //错误的，并且不用写
		 /*void operator=(const self& it) const
		 {
			 _node = it;
		 }*/

	 };

	 

	template<class T>
	class my_list
	{
	public:
		typedef list_node<T> node;
		typedef _list_iterator<T, T&, T*> iterator;
		typedef _list_iterator<T, const T&, const T*> const_iterator;
		iterator begin()
		{
			return _head->_next;
		}

		//尾结点下一个
		iterator end()
		{
			return _head;
		}

		const_iterator begin() const
		{
			return _head->_next;
		}

		const_iterator end() const
		{
			return _head;
		}

		//尾插
		void push_back(const T& val)
		{
			//newnode = list_node(val);类型不匹配，list_node(val)是临时对象
			node* newnode = new node(val);
			node* _cur = _head->_prev;
			_cur->_next = newnode;
			newnode->_prev = _cur;
			newnode->_next = _head;
			_head->_prev = newnode;
			_size++;
		}

		//尾删
		void pop_back()
		{
			assert(!my_list_empty());
			node* del = _head->_prev;
			node* prev = del->_prev;
			delete del;
			_head->_prev = prev;
			prev->_next = _head;
			_size--;

		}

		//头插
		void push_front(const T& val)
		{
			node* newnode = new node(val);
			newnode->_next = _head->_next;
			_head->_next->_prev = newnode;
			_head->_next = newnode;
			newnode->_prev = _head;
			_size++;
		}

		//头删
		void pop_front()
		{
			assert(!my_list_empty());
			node* del = _head->_next;
			node* next = del->_next;
			delete del;
			_head->_next = next;
			next->_prev = _head;
			_size--;
		}

		void print()
		{
			 iterator it = begin();
			 cout << "_head->";
			while (it != end())
			{
				cout << *it << "->";
				++it;
			}
			cout << "_head";
			cout << endl;

		}

		bool my_list_empty() const
		{
			return !_size;
		}

		//空初始化链表
		my_list()
		{
			my_list_init();
		}
		
		//my_list() = default;//强制调用默认构造

		void swap(my_list<T>& li)
		{
			std::swap(_head, li._head);
			std::swap(_size, li._size);
		}

		//赋值重载不能改动到other
		my_list& operator=( my_list other)
		{
			swap(other);
			return *this;
		}

		//拷贝构造,有指针要深拷贝，同时也要写复制重载和显示析构
		my_list(const my_list<T>& other)
		{
			//空初始化
			my_list_init();
			for (const auto& val : other)
			{
				push_back(val);
				
			}
		}



		//(委托构造)my_list(size_t n, const T& val):my_list()//n个结点值为val的链表
		my_list(size_t n, const T& val)//n个结点值为val，构造函数里不能调用其它构造函数，除非委托构造
		{
			my_list_init();
			while (n--)
			{
				push_back(val);
			}
		}

		

		//std::initiallizer_list支持花括号初始化
		my_list(std::initializer_list<T> li)
		{
			my_list_init();
			for (const auto& val : li)
			{
				push_back(val);
			}
		}

		~my_list()
		{
			assert(_head);
			  node* it = _head->_prev;
			while (it != _head)
			{
				 node* temp = it->_prev;
				delete it;
				it = temp;
			}
			delete _head;
			_head = nullptr;
		}

	private:
		//空初始化
		void my_list_init()
		{
			_head = new node;
			_head->_next = _head;
			_head->_prev = _head;
		}

		node* _head = nullptr;
		size_t _size = 0;//判空用
	};
}

