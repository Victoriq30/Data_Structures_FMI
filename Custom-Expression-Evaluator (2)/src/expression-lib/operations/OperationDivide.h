#pragma once
#include "Operation.h"


class OperationDivide : public Operation
{
public:
	OperationDivide(char symbol, SmallInt priority, bool isLeftAssosiative);
	virtual OperandType apply(OperandType l, OperandType r) const override;
};

