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
	Exam exam2=exam1;
	exam1.display();
	exam2.display();
	exam2.update("Amrat");
	exam2.display();
	exam1.display();
	// both values are changing together because copy and original both are pointing the same address
	// so change in value may affect both due to having same address
}