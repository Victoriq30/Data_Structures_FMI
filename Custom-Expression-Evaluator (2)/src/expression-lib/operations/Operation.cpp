#include "Operation.h"


Operation::Operation(char symbol, SmallInt priority, bool isLeftAssociative) 
{
	if ('A' <= symbol && symbol <= 'Z') symbol = symbol - 'A' + 'a';
	this->symbol = symbol;
	this->priority = priority;
	this->isLeftAssociative = isLeftAssociative;
}

char Operation::getSymbol() const
{
	return this->symbol;
}

SmallInt Operation::getPriority() const
{
	return this->priority;
}

bool Operation::getIsLeftAssociative() const
{
	return this->isLeftAssociative;
}
