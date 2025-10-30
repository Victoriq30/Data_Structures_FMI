#pragma once
#include <istream>
#include <vector>

#include "Operation.h"

class OperationRepository
{
public:
	void Initialize(std::istream& operationStream);
	~OperationRepository();

	Operation& getOperation(char symbol) const;

private:
	void freeMemory();

private:
	std::vector<Operation*> operations;
};

