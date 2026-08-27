#include<iostream>
using namespace std;
class Box{
	int* n;
	public:
		Box(int m)
		{
			n = new int;
			*n = m;
			cout<<"\nNew memory Created\n";
		}
		Box(const Box &obj)
		{
			n = new int;
			*n = *obj.n;
		}
		Box& operator=(const Box &obj)
		{
			if(this == &obj)
				return *this;
				
			delete n;
			n = new int;
			*n = *obj.n;
			
			return *this;
		}
		void update(int k)
		{
			*n = k;
		}
		void display()
		{
			cout<<"Value is : "<<*n<<endl;
		}
		~Box()
		{
			delete n;
			cout<<"\nMemory Cleared\n";
		}
};
int main()
{
	Box box1(7);
	Box box2(9);
	box1 = box1;
	box1.display();
	box2.display();
	box2 = box1;
	box1.display();
	box2.display();
	return 0;
}