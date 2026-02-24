#include <Windows.h>
#include <fstream>
#include <iostream>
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
	cout << "[REPORTER][STARTED]: Reporter started succesfully\n";

	if (args_count != 4)
	{
		cout << "[REPORTER][ERROR]: Args count is not 4\n";
		cout << "[REPORTER]: Usage: Reporter.exe <filename in> <filename out> <payment>\n";
		return 1;
	}

	string filename_in = args[1];
	string filename_out = args[2];
	double payment = stod(args[3]);

	ifstream in(filename_in, ios::binary);
	ofstream out(filename_out);

	out << "[REPORTER]: Report for file <" << filename_in << ">\n";
	out << "Number\tName\tHours\tSalary\n";

	employee emp;
	while (in.read((char*)&emp, sizeof(employee)))
	{
		out << emp.num << '\t' << emp.name << '\t' << emp.hours << '\t' << static_cast<double>(emp.hours) * payment << '\n';
	}

	in.close();
	out.close();
	return 0;
}