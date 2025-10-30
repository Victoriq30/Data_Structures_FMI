#pragma once
#include <istream>
#include <vector>

#include"Operation.h"


class OperationDataCollector
{
public:
	static void collect(std::istream& stream, std::vector<Operation*>& operations);

private:
	static Operation* readOperationFrom(std::istream& stream);
};

