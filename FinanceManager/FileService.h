#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <sstream>
#include "Account.h"
#include "Expense.h"
#include "Card.h"
#include "Wallet.h"

class FileService
{
private:
	static const std::string accountsFile;
	static const std::string expensesFile;
	static const std::string reportFile;
	static const std::string ratingFile;

public:
	static void saveAccounts(const std::vector<Account*>& accounts);
	static std::vector<Account*> loadAccounts();

	static void saveExpenses(const std::vector<Expense>& expenses);
	static std::vector<Expense> loadExpenses();

	static void saveReport(std::string_view dayReport,
		std::string_view weekReport,
		std::string_view monthReport);
	static std::string loadReport();

	static void saveRating();
	static std::string loadRating();
};