#include "Wallet.h"

void Wallet::showInfo() const
{
	std::cout << "Гаманець ID: " << id <<
		"\nІм'я: " << name <<
		"\nБаланс: " << balance <<
		std::endl;
}