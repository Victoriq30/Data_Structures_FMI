#include "OperationAdd.h"


OperationAdd::OperationAdd(char symbol, SmallInt priority, bool isLeftAssociative) 
	: Operation(symbol, priority, isLeftAssociative) 
{ }

OperandType OperationAdd::apply(OperandType l, OperandType r) const
{
	return l + r;
}