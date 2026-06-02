#pragma once
#include <string>
#include "Account.h"

class Card :
    public Account
{
private:
    std::string cardType;

public:
	Card(int id, std::string_view name, double balance, std::string_view cardType)
		: Account{ id, name, balance },
		cardType{ cardType }
	{
	}

	void showInfo() const override;
	std::string getCardType() const override { return cardType; }
};