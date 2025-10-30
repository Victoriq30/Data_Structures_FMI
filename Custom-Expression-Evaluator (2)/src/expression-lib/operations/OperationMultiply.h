#pragma once
#include "Operation.h"


class OperationMultiply : public Operation
{
public:
	OperationMultiply(char symbol, SmallInt priority, bool isLeftAssosiative);
	virtual OperandType apply(OperandType l, OperandType r) const override;
};

