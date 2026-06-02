#pragma once
#include <string>
#include <iostream>

class Account
{
protected:
	int id;
	std::string name;
	double balance;

public:
	Account(int id, std::string_view name, double balance)
		: id{ id },
		name{ name },
		balance{ balance }
	{ }

	virtual ~Account() = default;

	void deposit(double amount);
	void withdraw(double amount);
	virtual void showInfo() const = 0;

	int getId() const { return id; }
	std::string getName() const { return name; }
	double getBalance() const { return balance; }
};