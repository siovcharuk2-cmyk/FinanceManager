#include "FinanceManager.h"

void FinanceManager::addWallet()
{
	std::string name;
	double balance;
	int id;

	std::cout << "Введіть назву гаманця: ";
	std::getline(std::cin, name);
	std::cout << "Введіть початковий баланс: ";
	std::cin >> balance;
	std::cin.ignore();

	std::fstream lastIDFile("lastID.txt", std::ios::app);
	if (lastIDFile.is_open())
	{
		lastIDFile >> id;
		lastIDFile << id + 1;
		lastIDFile.close();
	}
	else
	{
		std::cout << "Не вдалося додати гаманець\n";
		return;
	}

	accounts.push_back(new Wallet(id, name, balance));
	std::cout << "Гаманець додано з ID: " << id << std::endl;
}

void FinanceManager::addCard()
{
	std::string name, cardType;
	double balance;
	int id;

	std::cout << "Введіть назву картки: ";
	std::getline(std::cin, name);
	std::cout << "Введіть початковий баланс: ";
	std::cin >> balance;
	std::cin.ignore();
	std::cout << "Введіть тип картки: ";
	std::getline(std::cin, cardType);

	std::fstream lastIDFile("lastID.txt", std::ios::app);
	if (lastIDFile.is_open())
	{
		lastIDFile >> id;
		lastIDFile << id + 1;
		lastIDFile.close();
	}
	else
	{
		std::cout << "Не вдалося додати картку\n";
		return;
	}

	accounts.push_back(new Card(id, name, balance, cardType));
	std::cout << "Картку додано з ID: " << id << std::endl;
}

void FinanceManager::showAllAccounts() const
{
	if (accounts.empty())
	{
		std::cout << "Пусто\n";
		return;
	}

	for (const auto& account : accounts)
	{
		account->showInfo();
		std::cout << "-------------------\n";
	}
}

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
	account->deposit(amount);
	std::cout << "Депозит успішний. Новий баланс: " << account->getBalance() << std::endl;
}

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
	date = std::to_string(now->tm_year + 1900) + "-" +
		std::to_string(now->tm_mon + 1) + "-" +
		std::to_string(now->tm_mday);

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

	account->withdraw(amount);
	expenses.push_back(Expense(id, date, category, amount));

	std::cout << "Витрата додана. Новий баланс: " << account->getBalance() << std::endl;
}