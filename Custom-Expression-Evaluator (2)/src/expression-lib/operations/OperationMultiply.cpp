#include "OperationMultiply.h"


OperationMultiply::OperationMultiply(char symbol, SmallInt priority, bool isLeftAssociative) 
	: Operation(symbol, priority, isLeftAssociative) 
{ }

OperandType OperationMultiply::apply(OperandType l, OperandType r) const
{
	return l * r;
}
