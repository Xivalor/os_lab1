#include <Windows.h>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct employee 
{
	int num;
	char name[10];
	double hours;
};

int main(int args_count, char* args[])
{
	cout << "[CREATOR][STARTED]: Creator started succesfully\n";

	if (args_count != 3)
	{
		cout << "[CREATOR][ERROR]: Args count is not 3\n";
		cout << "[CREATOR]: Usage: Creator <filename> <count>\n";
		return 1;
	}

	const char* filename = args[1];
	int count = stoi(args[2]);
	
	ofstream out(filename, ios::binary);

	if (!out)
	{
		cout << "[CREATOR][ERROR]: Error opening file\n";
		return 1;
	}

	employee emp;

	for (int i = 0; i < count; ++i)
	{
		cout << "[CREATOR]: Writing info about employee " << i + 1 << " started\n";
		cout << "Employee ID: ";
		cin >> emp.num;
		cout << "Employee name: ";
		cin >> emp.name;
		cout << "Employee hours: ";
		cin >> emp.hours;
		cout << "[CREATOR]: Writing info about employee " << i + 1 << " finished\n";

		out.write((char*)&emp, sizeof(employee));
	}

	out.close();
	return 0;
}
