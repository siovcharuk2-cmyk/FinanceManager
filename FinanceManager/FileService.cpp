#include "FileService.h"

const std::string FileService::accountsFile = "accounts.txt";
const std::string FileService::expensesFile = "expenses.txt";
const std::string FileService::reportFile = "report.txt";
const std::string FileService::ratingFile = "rating.txt";

void FileService::saveAccounts(const std::vector<Account*>& accounts)
{
	std::ofstream outFile(accountsFile);
	if (!outFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для запису: " << accountsFile << std::endl;
		return;
	}

	for (const auto& account : accounts)
	{
		if (account->getCardType().empty())
			outFile << account->getId() << " " << account->getName() << " " << account->getBalance() << "\n";
		else
			outFile << account->getId() << " " << account->getName() << " " << account->getBalance() << " " << account->getCardType() << "\n";
	}
}

std::vector<Account*> FileService::loadAccounts()
{
	std::ifstream inFile(accountsFile);
	if(!inFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для читання: " << accountsFile << std::endl;
		return {};
	}

	std::vector<Account*> accounts;
	int id;
	std::string name, cardType;
	double balance;

	while (inFile >> id >> name >> balance)
	{
		if (inFile.peek() == '\n' || inFile.peek() == EOF)
			accounts.push_back(new Wallet(id, name, balance));
		else
		{
			inFile >> cardType;
			accounts.push_back(new Card(id, name, balance, cardType));
		}
	}

	return accounts;
}

void FileService::saveExpenses(const std::vector<Expense>& expenses)
{
	std::ofstream outFile(expensesFile);
	if (!outFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для запису: " << expensesFile << std::endl;
		return;
	}

	for (const auto& expense : expenses)
		outFile << expense.getId() << " " << expense.getDate() << " " << expense.getCategory() << " " << expense.getAmount() << "\n";
}

std::vector<Expense> FileService::loadExpenses()
{
	std::ifstream inFile(expensesFile);
	if (!inFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для читання: " << expensesFile << std::endl;
		return {};
	}

	std::vector<Expense> expenses;
	int id;
	std::string date, category;
	double amount;

	while (inFile >> id >> date >> category >> amount)
		expenses.push_back(Expense(id, date, category, amount));

	return expenses;
}

void FileService::saveReport(std::string_view dayReport,
	std::string_view weekReport,
	std::string_view monthReport)
{
	std::ofstream outFile(reportFile);
	if (!outFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для запису: " << reportFile << std::endl;
		return;
	}

	outFile << dayReport << "\n\n";
	outFile << weekReport << "\n\n";
	outFile << monthReport << "\n";
}

std::string FileService::loadReport()
{
	std::ifstream inFile(reportFile);
	if (!inFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для читання: " << reportFile << std::endl;
		return {};
	}

	std::stringstream buffer;
	buffer << inFile.rdbuf();

	return buffer.str();
}

void FileService::saveRating()
{
	std::ofstream outFile(ratingFile);
	if (!outFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для запису: " << ratingFile << std::endl;
		return;
	}

	// Запис рейтингу у файл
}

std::string FileService::loadRating()
{
	std::ifstream inFile(ratingFile);
	if (!inFile.is_open())
	{
		std::cerr << "Помилка відкриття файлу для читання: " << ratingFile << std::endl;
		return {};
	}

	// Читання рейтингу з файлу
	return {};
}