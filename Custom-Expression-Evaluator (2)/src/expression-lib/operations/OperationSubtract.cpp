#include "OperationSubtract.h"


OperationSubtract::OperationSubtract(char symbol, SmallInt priority, bool IsLeftAssosiative) 
	: Operation(symbol, priority, IsLeftAssosiative) 
{}

OperandType OperationSubtract::apply(OperandType l, OperandType r) const
{
	return l - r;
}
