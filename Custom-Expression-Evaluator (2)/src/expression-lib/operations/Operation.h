#pragma once
#include"Types.h"


class Operation
{
public:
	Operation(char symbol, SmallInt priority, bool isLeftAssociative);
	char getSymbol() const;
	SmallInt getPriority() const;
	bool getIsLeftAssociative() const;
	virtual OperandType apply(OperandType l, OperandType r) const = 0;

private:
	char symbol;
	SmallInt priority;
	bool isLeftAssociative;
};


