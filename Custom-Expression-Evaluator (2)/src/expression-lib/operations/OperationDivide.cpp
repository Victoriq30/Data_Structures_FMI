#include "OperationDivide.h"


OperationDivide::OperationDivide(char symbol, SmallInt priority, bool isLeftAssosiative) 
	: Operation(symbol,priority,isLeftAssosiative) 
{}

OperandType OperationDivide::apply(OperandType l, OperandType r) const
{
	return l / r;
}
