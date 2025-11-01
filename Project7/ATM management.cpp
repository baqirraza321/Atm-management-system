#include<iostream>
#include<fstream>
using namespace std;
class Bank {
private:

	int acc;
	int pin;
	double bal;

public:
	Bank(int a, int p, double b) {
		acc = a;
		pin = p;
		bal = b;
	}
	int get_acc() {
		return acc;
	}

	bool v_pin(int in_pin) {
		return pin == in_pin;
	}

	int get_pin() {
		return pin;
	}
	double get_bal() {
		return bal;
	}

	void withdraw(int amount) {
		if (amount >= bal) {
			bal -= amount;
		}
		else {
			cout << "Insufficent balance!" << endl;
		}
	}
	void depo(int amount) {
		bal += amount;
	}
	void change_pin(int epin) {
		pin = epin;
	}

};
void file_size(int& rows, int& col,ifstream& read) {
	char waste[200];
	while (read.getline(waste, 200)) {
		rows++;
	}
	read.clear();
	read.seekg(0);

	char w2[30];
	read.getline(w2, 30);
	for (int i = 0; w2[i]!='\0'; i++)
	{
		if (w2[i] == ',') {
			col++;
		}
	}
	col++;
	read.clear();
	read.seekg(0);
}
void display(Bank** arr, int rows) {
	for (int i = 0; i < rows; i++)
	{
		cout << "Account number: " << arr[i]->get_acc() << ", Pin: " << arr[i]->get_pin() << ", Balance: " << arr[i]->get_bal() << endl;
	}
}
int main() {
	ifstream read("a.txt");
	if (!read) {
		cout << "Error opening the file!";
	}

	int rows = 0, col = 0;
	file_size(rows, col, read);

	Bank** array = new Bank * [rows];
	for (int i = 0; i < rows; i++)
	{
		int ac, pin;
		double bal;
		char comma;
		read >> ac >> comma >> pin >> comma >> bal;
		array[i] = new Bank(ac, pin, bal); 
	}
	display(array, rows);

	// logic starts here

	int in_acc, in_pin;
	cout << "Enter account number: ";
	cin >> in_acc;
	bool f = false;
	Bank* current = nullptr;
	for (int i = 0; i < rows; i++)
	{
		if (in_acc == array[i]->get_acc()) {
			cout << "......Account found......" << endl;
			current = array[i];
			f = true;
			break;
		}
	}
	bool flap = false;
	if (f == true) {
		cout << "Enter your PIN: ";
		cin >> in_pin;
		if (in_pin == current->get_pin()) {
			flap = true;
		}
	}

	if (flap == true) {
		char choice;
		do {
			cout << "Press a to withdraw money" << endl;
			cout << "Press b to deposit money" << endl;
			cout << "Press c to check balance" << endl;
			cout << "Press d to change pin" << endl;
			cout << "Press e to exit" << endl;
			cin >> choice;
			if (choice == 'a') {
				int am;
				cout << "Enter amount to withdraw: ";
				cin >> am;

				current->withdraw(am);
			}
			else if (choice == 'b') {
				int am;
				cout << "Enter amount to deposit: ";
				cin >> am;

				current->depo(am);
			}
			else if (choice == 'c') {
				cout << "Your current balance is: ";
				cout << current->get_bal() << " rupees.";
			}
			else if (choice == 'd') {
				int npin;
				cout << "Enter the new pin: ";
				cin >> npin;

				current->change_pin(npin);
			}
		} while (choice != 'e');
		ofstream write("a.txt");
		if (!write) {
			cout << "Error opening file for writing!" << endl;
		}
		else {
			for (int i = 0; i < rows; i++) {
				write << array[i]->get_acc() << ","
					<< array[i]->get_pin() << ","
					<< array[i]->get_bal() << endl;
			}
			write.close();
			cout << "\n Changes saved to file successfully!\n";
		}
	}


	for (int i = 0; i < rows; i++)
	{
		delete array[i];
	}
	delete[] array;
}