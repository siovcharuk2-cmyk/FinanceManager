#pragma once
#include <ctime>
#include <vector>
#include <fstream>
#include <string>
#include <iostream>
#include "Wallet.h"
#include "Card.h"
#include "Expense.h"
#include "Account.h"

class FinanceManager
{
private:
	std::vector<Account*> accounts;
	std::vector<Expense> expenses;

public:
	FinanceManager() = default;

	void addWallet();
	void addCard();
	void showAllAccounts() const;

	Account& findById(int id) const;
	void deposit();
	void addExpense();

	std::vector<Expense> getExpenses() const { return expenses; }

};

