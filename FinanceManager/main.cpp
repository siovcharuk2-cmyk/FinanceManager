#define _CRT_SECURE_NO_WARNINGS
#include "FinanceManager.h"
#include "FileService.h"
#include <windows.h>
#include <cstdlib>

int main()
{
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);

	FinanceManager manager;
	manager.setAccount(FileService::loadAccounts());
	manager.setExpenses(FileService::loadExpenses());

	while (true)
	{
		std::cout << 
			"--------------------------------\n" <<
			"1. Додати гаманець/карту\n" <<
			"2. Показати всі рахунки\n" <<
			"3. Поповнити баланс\n" <<
			"4. Додати витрату\n" <<
			"5. Переглянути звіт\n" <<
			"6. Переглянути рейтинг\n" <<
			"0. Вихід\n" <<
			"> ";
		int choice;
		std::cin >> choice;
		std::cin.ignore();
		system("cls");

		switch (choice)
		{
		case 1:
		{
			std::cout <<
				"1. Додати гаманець\n" <<
				"2. Додати картку\n" <<
				"> ";
			int accountType;
			std::cin >> accountType;
			std::cin.ignore();

			switch (accountType)
			{
			case 1: manager.addWallet(); break;
			case 2: manager.addCard(); break;
			default: std::cout << "Невірний вибір\n"; break;
			}
			break;
		}
		case 2: manager.showAllAccounts(); break;
		case 3: manager.deposit(); break;
		case 4: manager.addExpense(); break;
		case 5:
		{
			std::string report = FileService::loadReport();
			if (!report.empty())
				std::cout << report << std::endl;
			else
				std::cout << "Немає звіту для перегляду\n";
			break;
		}
		case 6:
		{
			std::string rating = FileService::loadRating();
			if (!rating.empty())
				std::cout << rating << std::endl;
			else
				std::cout << "Немає рейтингу для перегляду\n";
			break;
		}
		case 0: return 0;
		default: std::cout << "Невірний вибір\n"; break;
		}
	}
}