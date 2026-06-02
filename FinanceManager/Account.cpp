#include "Account.h"

bool Account::deposit(double amount)
{
	if (amount > 0)
		balance += amount;
	else
	{
		std::cout << "Сума депозиту повинна бути додатною\n";
		return false;
	}
	return true;
}

bool Account::withdraw(double amount)
{
	if (amount < 0)
	{
		std::cout << "Невірна сума зняття\n";
		return false;
	}
	else if (amount > balance)
	{
		std::cout << "Недостатньо коштів\n";
		return false;
	}
	else
		balance -= amount;
	return true;
}

