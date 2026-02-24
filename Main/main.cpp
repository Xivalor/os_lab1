#include <Windows.h>
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main()
{
	cout << "[MAIN][STARTED]: Main started succesfully\n";

	string filename_in;
	int count;

	cout << "[MAIN]: Enter name of input file: ";
	cin >> filename_in;
	cout << "[MAIN]: Enter number of records: ";
	cin >> count;

	STARTUPINFOA si;
	PROCESS_INFORMATION pi;

	string commandLine = "Creator.exe " + filename_in + " " + to_string(count);

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	if (!CreateProcessA(
		NULL,
		(LPSTR)commandLine.c_str(),
		NULL,
		NULL,
		FALSE,
		0,
		NULL,
		NULL,
		&si,
		&pi))
	{
		cout << "[MAIN][ERROR]: Creator not started\n";
		return 1;
	}

	WaitForSingleObject(pi.hProcess, INFINITE);
	
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);

	cout << "[MAIN][FINISHED]: Creator finished\n";

	string filename_out;
	double payment;

	cout << "[MAIN]: Enter name of output file: ";
	cin >> filename_out;
	cout << "[MAIN]: Enter payment value: ";
	cin >> payment;

	commandLine = "Reporter.exe " + filename_in + " " + filename_out + " " + to_string(payment);

	ZeroMemory(&si, sizeof(si));
	si.cb = sizeof(si);
	ZeroMemory(&pi, sizeof(pi));

	if (!CreateProcessA(
		NULL,
		(LPSTR)commandLine.c_str(),
		NULL,
		NULL,
		FALSE,
		0,
		NULL,
		NULL,
		&si,
		&pi))
	{
		cout << "[MAIN][ERROR]: Reporter not started\n";
		return 1;
	}

	WaitForSingleObject(pi.hProcess, INFINITE);

	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);

	cout << "[MAIN][FINISHED]: Reporter finished\n";

	ifstream report(filename_out);
	string line;

	while(getline(report, line))
	{
		cout << line << '\n';
	}

	cout << "[MAIN][FINISHED]: Main finished succesfully\n";
	return 0;
}