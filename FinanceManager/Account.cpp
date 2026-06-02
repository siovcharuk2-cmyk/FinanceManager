#include "Account.h"

void Account::deposit(double amount)
{
	if (amount > 0)
		balance += amount;
	else
		std::cout << "Сума депозиту повинна бути додатною\n";
}

void Account::withdraw(double amount)
{
	if (amount < 0)
		std::cout << "Невірна сума зняття\n";
	else if (amount > balance)
		std::cout << "Недостатньо коштів\n";
	else
		balance -= amount;
}

