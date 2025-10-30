#pragma once
#include"Operation.h"

class OperationSubtract : public Operation
{
public:
	OperationSubtract(char symbol, SmallInt priority, bool IsLeftAssosiative);
    virtual OperandType apply(OperandType l, OperandType r) const override;
};

