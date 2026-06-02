#include "Account.h"

void Account::deposit(double amount)
{
	if (amount > 0)
		balance += amount;
	else
		std::cout << "Deposit amount must be positive\n";
}

void Account::withdraw(double amount)
{
	if (amount > 0 && amount <= balance)
		balance -= amount;
	else
		std::cout << "Invalid withdrawal amount\n";
}

void Account::showInfo() const
{
	std::cout << "Wallet ID: " << id <<
		"\nName: " << name <<
		"\nBalance: " << balance <<
		std::endl;
}