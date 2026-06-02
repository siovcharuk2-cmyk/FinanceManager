#pragma once
#include <string>
#include "Account.h"

class Wallet :
    public Account
{
public:
    Wallet(int id, std::string_view name, double balance)
        : Account{ id, name, balance }
    { }

	void showInfo() const override;
};

