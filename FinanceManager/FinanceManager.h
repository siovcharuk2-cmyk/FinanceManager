#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <ctime>
#include <vector>
#include <fstream>
#include <string>
#include <iostream>
#include <cstdlib>
#include "Wallet.h"
#include "Card.h"
#include "Expense.h"
#include "Account.h"
#include "FileService.h"
#include "ReportService.h"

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
	void setAccount(std::vector<Account*> ac) { accounts = ac; }
	void setExpenses(std::vector<Expense> ex) { expenses = ex; }
};

