#pragma once
#include "Operation.h"


class OperationAdd : public Operation
{
public:
	OperationAdd(char symbol, SmallInt priority, bool isLeftAssociative);
	virtual OperandType apply(OperandType l, OperandType r) const override;
};

