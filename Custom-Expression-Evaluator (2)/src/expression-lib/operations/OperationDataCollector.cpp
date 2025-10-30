#include<exception>
#include<algorithm>

#include "OperationDataCollector.h"

#include "OperationAdd.h"
#include"OperationDivide.h"
#include"OperationSubtract.h"
#include"OperationMultiply.h"

#include <iostream>

void OperationDataCollector::collect(std::istream& f, std::vector<Operation*>& operations)
{
	try
	{
		while (f.peek() != EOF)
		{
			operations.emplace_back(OperationDataCollector::readOperationFrom(f));
		}
	}
	catch (const std::exception& e)
	{ }

	std::sort(operations.begin(), operations.end(), [](Operation* op1, Operation* op2) {return op1->getSymbol() < op2->getSymbol(); });
}

Operation* OperationDataCollector::readOperationFrom(std::istream& f)
{
	char symbol, operation;
	SmallInt priority;
	char associativity;

	f >> symbol >> operation >> priority >> associativity;

	if (!(('A' <= symbol && symbol <= 'Z') || ('a' <= symbol && symbol <= 'z')))
	{
		throw std::runtime_error("Invalid operation.");
	}

	std::cout << "'" << symbol << "' '" << operation << "' '" << priority << "' '" << associativity << std::endl;
	switch (operation)
	{
	case '+':
		return new OperationAdd(symbol, priority, associativity == 'L');
	case '-':
		return new OperationSubtract(symbol, priority, associativity == 'L');
	case '/':
		return new OperationDivide(symbol, priority, associativity == 'L');
	case '*':
		return new OperationMultiply(symbol, priority, associativity == 'L');
	default:
		std::cout << "'" << symbol << "' '" << operation << "' '" << priority << "' '" << associativity << std::endl;
		throw std::runtime_error("Invalid operation. Cannot read it from stream.");
	}
}
