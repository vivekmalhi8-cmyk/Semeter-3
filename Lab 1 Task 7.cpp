#include<iostream>
using namespace std;
class Student{
	int size;
	int* marks;
	public:
		Student(int* m, int s)
		{
			size = s;
			marks = new int[size];
			for(int i=0;i<size;i++)
			{
				marks[i] = m[i];
			}
		}
		Student(const Student &obj)
		{
			size = obj.size;
			marks = new int[size];
			for(int i=0;i<size;i++)
			{
				marks[i] = obj.marks[i];
			}
		}
		Student& operator=(const Student &obj)
		{
			if(this == &obj)
			{
				return *this;
			}
			
			delete[] marks;
			
			size = obj.size;
			marks = new int[size];
			for(int i=0;i<size;i++)
			{
				marks[i] = obj.marks[i];
			}
			return *this;	
		}
		void display()
		{
			cout<<"\nMarks are : ";
			for(int i=0;i<size;i++)
			{
				cout<<"  "<<marks[i];
			}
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
	int m1[]={89,57,78};
	Student s1(m1,3);
	Student s2 = s1; // It is forming of copy of a object which can be changed after as generated deep copy
	s1.display();
	s2.display();
	s1.update(2,90);
	cout<<"\n\nDisplay After Changing\n";
	s1.display();
	s2.display();
	
	cout<<"\n\nDisplay After Operator Usage\n";
	s1 = s2; //Here with the use of operator we are equating the values of both objects s1 and s2
	s1.display();
	s2.display();
}