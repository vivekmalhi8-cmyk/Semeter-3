#include<iostream>
using namespace std;
class Student{
	string name;
	int size;
	int* marks;
	public:
		Student(string name, int size, int* m)
		{
			this->name = name;
			this->size = size;
			marks = new int[size];
			for(int i=0;i<size;i++)
			{
				marks[i] = m[i];
			}
		}
		Student(const Student &obj)
		{
			name = obj.name;
			size = obj.size;
			marks = new int[size];
			for(int i=0;i<size;i++)
			{
				marks[i] = obj.marks[i];
			}
		}
		Student& operator=(const Student& obj)
		{
			if(this == &obj)
				return *this;
			
			delete[] marks;
			name = obj.name;
			size = obj.size;
			marks = new int[size];
			for(int i=0;i<size;i++)
			{
				marks[i] = obj.marks[i];
			}
		}
		void display()
		{
			cout<<"Name : "<<name<<endl;
			cout<<"Marks = ";
			for(int i=0;i<size;i++)
			{
				cout<<"  "<<marks[i];
			}
			cout<<endl;
		}
		void update(int index, int mark)
		{
			marks[index] = mark;
		}
		~Student()
		{
			delete[] marks;
		}
};
int main()
{
	int m[]={78,98,89,90};
	Student s1("Vivek",4,m);
	Student s2 = s1;
	s1 = s1;
	s1.display();
	s2.display();
	s1.update(2,100);
	s1.update(0,90);
	s1.display();
	s2.display();
	s1 = s2;
	s1.display();
	s2.display();
	return 0;
}