#include <iostream>
using namespace std;

class Test
{
public:
	int value;
	Test(int v) :value(v)
	{
		cout << "test(" << value << ") created" << endl;
	}
	~Test()
	{
		cout << "test(" << value << ") destroyed" << endl;
	}
	void Show() const
	{
		cout << "test value: " << value << endl;
	}

};
//unique_ptr
template <typename T>
class UniquePtr
{
private: 
	T* ptr;
public:
	UniquePtr(T* p = nullptr) : ptr(p) {}

	~UniquePtr()
	{
		delete ptr;
	}
	//copy
	UniquePtr(const UniquePtr&) = delete;
	UniquePtr& operator = (const UniquePtr&) = delete;
	//move
	UniquePtr(UniquePtr&& other)
	{
		ptr = other.ptr;
		other.ptr = nullptr;
	}
	UniquePtr& operator = (UniquePtr&& other)
	{
		if (this != &other)
		{
			delete ptr;
			ptr = other.ptr;
			other.ptr = nullptr;
		}
		return *this;
	}
	T& operator*() const
	{
		return *ptr;
	}
	T* operator->() const
	{
		return ptr;
	}
	T* get() const
	{
		return ptr;
	}
	T* release()
	{
		T* temp = ptr;
		ptr = nullptr;
		return temp;
	}
	void reset(T* p = nullptr)
	{
		delete ptr;
		ptr = p;
	}

};

//shared_ptr
template <typename T>
class SharedPtr
{
private:
	T* ptr;
	int* count;
	void Cleanup()
	{
		if (count != nullptr)
		{
			(*count)--;
			if (*count == 0)
			{
				delete ptr;
				delete count;
			}
		}
	}
public:
	SharedPtr(T* p = nullptr) : ptr(p) 
	{
		if (ptr != nullptr)
		{
			count = new int(1);
		}
		else
		{
			count = nullptr;
		}
	}
	SharedPtr(const SharedPtr& other)
	{
		ptr = other.ptr;
		count = other.count;
		if (count != nullptr)
		{
			(*count)++;
		}
	}
	SharedPtr& operator=(const SharedPtr& other)
	{
		if (this != &other)
		{
			Cleanup();
			ptr = other.ptr;
			count = other.count;
			if (count != nullptr)
			{
				return *this;
			}
		}
	}
	~SharedPtr()
	{
		Cleanup();
	}
	T& operator*() const
	{
		return *ptr;
	}
	T* operator->() const
	{
		return ptr;
	}
	T* get() const
	{
		return ptr;
	}
};

int main()
{
	cout << "Testing UniquePtr" << endl;
	{
		UniquePtr<Test> u1(new Test(10));
		u1->Show();
		UniquePtr<Test> u2 = move(u1);
		u2->Show();
	}
	cout << "Testing SharedPtr" << endl;
	{
		SharedPtr<Test> s1(new Test(10));
		s1->Show();
		SharedPtr<Test> s2 = s1;
		SharedPtr<Test> s3;
		s3 = s2;
	
	}
}