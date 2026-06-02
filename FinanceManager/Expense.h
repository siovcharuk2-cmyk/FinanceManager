#pragma once
#include <string>

class Expense
{
private:
	int id;
	std::string date;
	std::string category;
	double amount;

public:
	Expense(int id, std::string_view date, std::string_view category, double amount)
		: id{ id },
		date{ date },
		category{ category },
		amount{ amount }
	{ }

	int getId() const { return id; }
	std::string getDate() const { return date; }
	std::string getCategory() const { return category; }
	double getAmount() const { return amount; }
};