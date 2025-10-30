#include<exception>
#include<fstream>
#include<iostream>
#include<algorithm>

#include "OperationRepository.h"

#include "OperationDataCollector.h"


const SmallInt INITIAL_SET_CAPACITY = 5;


void OperationRepository::Initialize(std::istream& f)
{
	try
	{
		OperationDataCollector::collect(f, this->operations);
	}
	catch (const std::exception& e)
	{
		this->freeMemory();
		throw std::runtime_error(e.what());
	}
}

OperationRepository::~OperationRepository()
{
	this->freeMemory();
}

Operation& OperationRepository::getOperation(char symbol) const
{
	if ('A' <= symbol && symbol <= 'Z') symbol = symbol - 'A' + 'a';
	size_t start = 0,
		mid,
		end = this->operations.size();
	while (end - start > 1)
	{
		mid = (start + end) / 2;
		if (this->operations[mid]->getSymbol() == symbol)
		{
			return *(this->operations[mid]);
		}
		else if (this->operations[mid]->getSymbol() < symbol)
		{
			start = mid;
		}
		else
		{
			end = mid;
		}
	}
	if (this->operations[start]->getSymbol() == symbol)
	{
		return *(this->operations[start]);
	}

	throw std::runtime_error("Invalid Op: '" + std::string(1, symbol) + "'");//"Operation not found.");
}

void OperationRepository::freeMemory()
{
	for (Operation* operation : this->operations)
	{
		delete operation;
		operation = nullptr;
	}
	this->operations.clear();
}
