#include "FinanceManager.h"

// ===============================
// |      Додавання гаманця      |
// ===============================
void FinanceManager::addWallet()
{
	std::string name;
	double balance;
	int id;

	std::cout << "Введіть назву гаманця: ";
	std::cin >> name;
	std::cin.ignore();
	std::cout << "Введіть початковий баланс: ";
	std::cin >> balance;
	std::cin.ignore();

	std::ifstream inFile("lastID.txt");
	if (inFile.is_open())
		inFile >> id;
	else
	{
		std::cout << "Не вдалося додати гаманець\n";
		return;
	}

	std::ofstream outFile("lastID.txt");
	if (outFile.is_open())
		outFile << id + 1;
	else
	{
		std::cout << "Не вдалося додати гаманець\n";
		return;
	}

	accounts.push_back(new Wallet(id, name, balance));
	FileService::saveAccounts(accounts);
	system("cls");
	std::cout << "Гаманець додано з ID: " << id << std::endl;
}

// ===============================
// |      Додавання картки       |
// ===============================
void FinanceManager::addCard()
{
	std::string name, cardType;
	double balance;
	int id;

	std::cout << "Введіть назву картки: ";
	std::cin >> name;
	std::cin.ignore();
	std::cout << "Введіть початковий баланс: ";
	std::cin >> balance;
	std::cin.ignore();
	std::cout << "Введіть тип картки: ";
	std::cin >> cardType;
	std::cin.ignore();

	std::ifstream inFile("lastID.txt");
	if (inFile.is_open())
		inFile >> id;
	else
	{
		std::cout << "Не вдалося додати гаманець\n";
		return;
	}

	std::ofstream outFile("lastID.txt");
	if (outFile.is_open())
		outFile << id + 1;
	else
	{
		std::cout << "Не вдалося додати гаманець\n";
		return;
	}

	accounts.push_back(new Card(id, name, balance, cardType));
	FileService::saveAccounts(accounts);
	system("cls");
	std::cout << "Картку додано з ID: " << id << std::endl;
}

// ===============================
// |  Показати гаманці та картки |
// ===============================
void FinanceManager::showAllAccounts() const
{
	if (accounts.empty())
	{
		std::cout << "Пусто\n";
		return;
	}

	for (const auto& account : accounts)
	{
		std::cout << "-------------------\n";
		account->showInfo();
	}
}

// ====================================
// |  Пошук картки або гаманця по ID  |
// ====================================
Account& FinanceManager::findById(int id) const
{
	if (accounts.empty())
		throw std::runtime_error("Гаманець або картка не знайдено");

	for (const auto& account : accounts)
	{
		if (account->getId() == id)
			return *account;
	}

	throw std::runtime_error("Гаманець або картка не знайдено");
}

// ===============================
// |      Внесення депозиту      |
// ===============================
void FinanceManager::deposit()
{
	std::cout << "Введіть id гаманця або картки для витрати: ";
	int id;
	std::cin >> id;
	std::cin.ignore();

	Account* account = nullptr;
	try
	{
		account = &findById(id);
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
		return;
	}

	std::cout << "Введіть суму депозиту: ";
	double amount;
	std::cin >> amount;
	std::cin.ignore();

	if (!account->deposit(amount))
		return;

	FileService::saveAccounts(accounts);
	system("cls");
	std::cout << "Депозит успішний. Новий баланс: " << account->getBalance() << std::endl;
}

// ===============================
// |       Внесення витрат       |
// ===============================
void FinanceManager::addExpense()
{
	std::cout << "Введіть id гаманця або картки для витрати: ";
	int id;
	std::cin >> id;
	std::cin.ignore();

	Account* account = nullptr;
	try
	{
		account = &findById(id);
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
		return;
	}

	std::string date, category;

	std::time_t t = std::time(nullptr);
	std::tm* now = std::localtime(&t);
	std::ostringstream dateStream;
	dateStream << (now->tm_year + 1900) << "-"
		<< std::setw(2) << std::setfill('0') << (now->tm_mon + 1) << "-"
		<< std::setw(2) << std::setfill('0') << now->tm_mday;
	date = dateStream.str();

	int categoryChoice;
	std::cout <<
		"Ввиберіть категорію витрат: \n" <<
		"1. Їжа\n" <<
		"2. Транспорт\n" <<
		"3. Розваги\n" <<
		"4. Інше\n" <<
		"> ";
	std::cin >> categoryChoice;
	std::cin.ignore();

	switch (categoryChoice)
	{
	case 1: category = "Їжа"; break;
	case 2: category = "Транспорт"; break;
	case 3: category = "Розваги"; break;
	case 4: category = "Інше"; break;
	default: std::cout << "Невірний вибір категорії\n"; return;
	}

	std::cout << "Введіть суму витрати: ";
	double amount;
	std::cin >> amount;
	std::cin.ignore();

	if (!account->withdraw(amount))
		return;

	expenses.push_back(Expense(id, date, category, amount));
	FileService::saveAccounts(accounts);
	FileService::saveExpenses(expenses);
	FileService::saveReport(ReportService::generateReportDay(expenses), ReportService::generateReportWeek(expenses), ReportService::generateReportMonth(expenses));
	FileService::saveRating();
	system("cls");
	std::cout << "Витрата додана. Новий баланс: " << account->getBalance() << std::endl;
}