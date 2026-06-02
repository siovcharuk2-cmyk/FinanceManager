#include "Card.h"

void Card::showInfo() const
{
	std::cout << "Card ID: " << id <<
		"\nІм'я: " << name <<
		"\nБаланс: " << balance <<
		"\nТип картки: " << cardType <<
		std::endl;
}