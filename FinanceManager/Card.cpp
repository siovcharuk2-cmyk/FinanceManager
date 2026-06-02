#include "Card.h"

void Card::showInfo() const
{
	std::cout << "Card ID: " << id <<
		"\nName: " << name <<
		"\nBalance: " << balance <<
		"\nCard Type: " << cardType <<
		std::endl;
}