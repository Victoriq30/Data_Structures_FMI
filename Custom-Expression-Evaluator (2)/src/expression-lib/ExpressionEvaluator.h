#pragma once
#include <istream>
#include <stack>
#include".\operations\OperationRepository.h"


class ExpressionEvaluator
{
public:
	ExpressionEvaluator(const char* expression, std::istream& operationsStream);
	OperandType evaluate();
	bool validate();


private:
	void validateExpression();

	struct IndexedOperand
	{
	public:
		size_t index;
		OperandType operand;

		IndexedOperand();
		IndexedOperand(size_t index, OperandType operand);
	};

	struct IndexedOperation
	{
	public:
		size_t index;
		Operation* operation;

		IndexedOperation(size_t index, Operation& operand);
	};

	static void evaluateLastHomogenousSequenceOfOperations(
		std::stack<IndexedOperand>& operands,
		std::stack<IndexedOperation>& operations
	);
	static void evaluateLastSubsequenceOfOperations(
		std::stack<IndexedOperand>& operands,
		std::stack<IndexedOperation>& operations,
		int openBracketIndex
	);

	void checkItHasWhiteSpaceOnLeft(size_t index) const;
	void checkItHasWhiteSpaceOnRight(size_t index) const;
	void checkItIsSurroundedWithWhiteSpace(size_t index) const;

	bool isNumberPart(size_t index) const;
	OperandType readNumber(size_t& index) const;

private:
	 std::string expression;
	OperationRepository operationRepository;
	std::istream& stream;
};

