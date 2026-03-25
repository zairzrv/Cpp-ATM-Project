// Final Project.cpp
// Daniel Hummel and Zair Ruiz-Velazquez
//

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

// These constants represent state income tax, social security tax, and
// medicare tax withheld for calculating net pay from gross pay
const double STATE_TAX = 0.05, SOCSEC = 0.062, MEDICARE = 0.0145;

// The Employee class holds variables for hourly pay, hours worked, name, and 
// member functions to set and retrieve these variables
class Employee
{
private:
	double payRate, hours;
	string name;
public:
	void setPay(double);
	double getPay();
	void setHours(double);
	double getHours();
	void setName(string);
	string getName();
};

// getEmployeeData creates an object of the Employee class, and goes through the steps
// of requesting and verifying user input to populate the variables within. It then 
// returns a copy of the Employee object
Employee getEmployeeData()
{
	
	Employee worker;
	double rate, hours;
	string name;

	cout << "Enter the employee's name: ";
	getline(cin, name);

	while (name.empty()) // Checking if user left the name empty
	{
		cout << "*ERROR* Empty employee name\n";
		cout << "Enter the employee's name: ";
		getline(cin, name);
	}
	worker.setName(name);

	cout << "Enter the employee's hourly pay rate: ";
	
	while (true) // Checking if value was stored, if not user likely entered incorrect input, ex. abc
	{
		if (cin >> rate)
			break;
		else
		{
			cout << "*ERROR* Invalid input. Please enter a valid numerical value\n";
			cout << "Enter hourly pay rate: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
	}
	while (rate < 0) // Ensuring user enters a positive number
	{
		cout << "*ERROR* Wage must be a positive number.\n Enter hourly pay rate: ";
		cin >> rate;
	}
	worker.setPay(rate);

	cout << "Enter the employee's hours worked for this pay period: ";
	while (true)
	{
		if (cin >> hours)
			break;
		else
		{
			cout << "*ERROR* Invalid input. Please enter a valid numerical value\n";
			cout << "Enter hours worked: ";
			cin.clear();
			cin.ignore(1000, '\n');
		}
	}
	while (hours < 0)
	{
		cout << "*ERROR* Hours must be a positive number.\nEnter hours worked: ";
		cin >> hours;
	}
	worker.setHours(hours);

	return worker;
}

// displayMenu clears the screen, and displays 
// the options to be selected by the user
void displayMenu()
{
	
	cout << "Payroll Calculation\n";
	cout << "1. Generate Payroll Information\n";
	cout << "2. Exit\n";
}

// getChoice obtains the user's input and verifies it mathces
// one of the choices from the menu, then passes the choice to main
int getChoice()
{
	int choice;

	cin >> choice;
	while (choice < 1 || choice > 2)
	{
		cin.clear();
		cin.ignore();
		cout << "Please make your selection from the options on screen" << endl;
		cin >> choice;
	}
	return choice;
}

int main()
{
	int choice;
	double gross, net;
	Employee dan;
    
    //file for info of employee
    ofstream stuff;
    stuff.open("employees.doc");

	cout << fixed << showpoint<< setprecision(2);

	do
	{
		displayMenu();
		choice = getChoice();
		if (choice != 2)
		{
			cin.get();

			dan = getEmployeeData();

			gross = dan.getHours() * dan.getPay();

			if (dan.getHours() > 80)
			{
				gross = (80 * dan.getPay()) + ((dan.getHours() - 80) * (dan.getPay() * 1.5));
				cout << "\nEmployee " << dan.getName() << " has received " << dan.getHours() - 80 << " hours of overtime pay" << endl;
			}
			else
				gross = dan.getHours() * dan.getPay();
			net = gross - (gross * STATE_TAX) - (gross * SOCSEC) - (gross * MEDICARE);

			cout << endl << left << setfill('.') << setw(20) << "Employee Name" << right << setw(15) << dan.getName() << endl;
			cout << left << setfill('.') << setw(20) << "Employee Wage" << right << setw(12) << dan.getPay() << "/hr" << endl;
			cout << left << setfill('.') << setw(20) << "Employee Hours" << right << setw(15) << dan.getHours() << endl;
			cout << left << setfill('.') << setw(20) << "Gross Pay" << right << setfill('.') << setw(15) << gross << endl;
			cout << left << setfill('.') << setw(20) << "Net Pay" << right << setfill('.') << setw(15) << net << endl;
			cout << "\nThe employees data has been saved to file 'employees'\n";

            //inputting information for the 'stuff' file
            stuff << fixed << showpoint << setprecision(2);
            stuff << endl << left << setfill('.') << setw(20) << "Employee Name" << right << setw(15) << dan.getName() << endl;
			stuff << left << setfill('.') << setw(20) << "Employee Wage" << right << setw(12) << dan.getPay() << "/hr" << endl;
			stuff << left << setfill('.') << setw(20) << "Employee Hours" << right << setw(15) << dan.getHours() << endl;
			stuff << left << setfill('.') << setw(20) << "Gross Pay" << right << setfill('.') << setw(15) << gross << endl;
			stuff << left << setfill('.') << setw(20) << "Net Pay" << right << setfill('.') << setw(15) << net << endl;
			
            cout << endl << "Press Enter to return to the menu";

			cin.get();
			cin.get();
		}
	} while (choice != 2);

     stuff.close();

	return 0;
}

// Public Member Function definitions
void Employee::setPay(double p)
{
	payRate = p;
}
double Employee::getPay()
{
	return payRate;
}
void Employee::setHours(double h)
{
	hours = h;
}
double Employee::getHours()
{
	return hours;
}
void Employee::setName(string n)
{
	name = n;
}
string Employee::getName()
{
	return name;
}