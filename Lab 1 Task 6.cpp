#include<iostream>
using namespace std;
class Exam{
	string name;
	string* n;
	public:
		Exam(string na)
		{
			name = na;
			n = new string(name);
		}
		Exam(const Exam &obj)
		{
			name = obj.name;
			n = new string(obj.name);
		}
		void update(string m)
		{
			*n = m;
		}
		void display()
		{
			cout<<"Name : "<<*n<<endl;
		}
		~Exam()
		{
			delete n;
		}
};
int main()
{
	Exam exam1("Vivek");
	Exam exam2=exam1; // here both will have different address and memory
	exam1.display();
	exam2.display();
	exam2.update("Amrat");
	exam2.display();
	exam1.display();
}