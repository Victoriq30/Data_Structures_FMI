#include <vector>

#include "ExpressionEvaluator.h"

#include <string>
#include <iostream>

const std::runtime_error INVALID_EXPRESSION_ERROR("Invalid expression.");
const std::runtime_error INVALID_BRACKETS_COMPOSITION_ERROR("Invalid brackets composition in expression.");
const std::string WHITESPACE = " \n\r\t\f\v";


ExpressionEvaluator::ExpressionEvaluator(const char* expression, std::istream& operationsStream)
	: stream(operationsStream)
{
	if (expression == nullptr)
	{
		throw std::runtime_error("Expression is null");
	}
	this->expression = expression;
}

OperandType ExpressionEvaluator::evaluate()
{
	if (this->expression.length() == 0)
	{
		return 0;
	}
	bool isAllWhitespace = true;
	for (size_t i = 0; i < this->expression.length(); ++i)
	{
		if (WHITESPACE.find(this->expression[i]) == std::string::npos)
		{
			isAllWhitespace = false;
			break;
		}
	}
	if (isAllWhitespace)
	{
		return 0;
	}

	this->validateExpression();

	std::stack<IndexedOperand> operands;
	std::stack <IndexedOperation> operations;
	std::stack<int> brackets;
	brackets.push(-1);

	for (size_t i = 0; i < this->expression.length(); ++i)
	{
		std::cout << "Index: " << i << std::endl;
		if (this->expression[i] == ' ')
		{
			continue;
		}
		if (this->expression[i] == '(')
		{
			ExpressionEvaluator::checkItIsSurroundedWithWhiteSpace(i);
			brackets.push((size_t)i);
		}
		else if (this->expression[i] == ')')
		{
			ExpressionEvaluator::checkItIsSurroundedWithWhiteSpace(i);
			if (brackets.empty())
			{
				throw INVALID_BRACKETS_COMPOSITION_ERROR;
			}

			this->evaluateLastSubsequenceOfOperations(operands, operations, brackets.top());
			brackets.pop();
		}
		else if (this->isNumberPart(i))
		{
			ExpressionEvaluator::checkItHasWhiteSpaceOnLeft(i);
			size_t index = i;
			std::cout << i << std::endl;
			IndexedOperand operand(index, this->readNumber(i));
			--i;
			std::cout << "Ha " << index << std::endl;
			ExpressionEvaluator::checkItHasWhiteSpaceOnRight(i);

			if (!operands.empty() && (int)operands.top().index > brackets.top() &&
				!(!operations.empty() && (int)operations.top().index > operands.top().index)
				)
			{
				throw INVALID_EXPRESSION_ERROR;
			}

			operands.push(operand);
		}
		else // Operation symbol
		{
			ExpressionEvaluator::checkItIsSurroundedWithWhiteSpace(i);
			operations.push(IndexedOperation(i, this->operationRepository.getOperation(this->expression[i])));
		}
	}

	if (brackets.size() != 1)
	{
		throw INVALID_BRACKETS_COMPOSITION_ERROR;
	}

	this->evaluateLastSubsequenceOfOperations(operands, operations, brackets.top());

	if (operands.size() != 1)
	{
		throw INVALID_EXPRESSION_ERROR;
	}

	if (!operations.empty())
	{
		throw INVALID_EXPRESSION_ERROR;
	}

	return operands.top().operand;
}

bool ExpressionEvaluator::validate()
{
	try
	{
		this->evaluate();
		return true;
	}
	catch (const std::exception&)
	{
		return false;
	}
}

void ExpressionEvaluator::validateExpression()
{
	bool containsOnlyAllowedSymbols = true;
	for (size_t i = 0; i < this->expression.length(); ++i)
	{
		if (!('A' <= this->expression[i] && this->expression[i] <= 'Z' ||
			'a' <= this->expression[i] && this->expression[i] <= 'z' ||
			'0' <= this->expression[i] && this->expression[i] <= '9' ||
			this->expression[i] == '-' ||
			WHITESPACE.find(this->expression[i]) != std::string::npos ||
			this->expression[i] == '(' ||
			this->expression[i] == ')')
			)
		{
			containsOnlyAllowedSymbols = false;
			break;
		}
	}

	if (!containsOnlyAllowedSymbols)
	{
		throw std::runtime_error("Contains illegal symbols");
	}

	try
	{
		this->operationRepository.Initialize(this->stream);
	}
	catch (const std::exception&)
	{
		throw std::runtime_error("can not read operations from  file.");
	}


	bool containsOnlyAllowedOperations = true;
	for (size_t i = 0; i < this->expression.length(); i++)
	{
		if ('A' <= this->expression[i] && this->expression[i] <= 'Z' || 'a' <= this->expression[i] && this->expression[i] <= 'z')
		{
			try
			{
				this->operationRepository.getOperation(this->expression[i]);
			}
			catch (const std::exception&)
			{
				containsOnlyAllowedOperations = false;
				break;
			}
		}
	}
	if (!containsOnlyAllowedOperations)
	{
		throw std::runtime_error("Contains illegal unknown operations.");
	}

	int brackets = 0;

	for (size_t i = 0; i < this->expression.length(); ++i)
	{
		if (this->expression[i] == '(')
		{
			++brackets;
		}
		if (this->expression[i] == ')')
		{
			if (brackets <= 0)
			{
				throw INVALID_BRACKETS_COMPOSITION_ERROR;
			}
			--brackets;
		}
	}
	if (brackets != 0)
	{
		throw INVALID_BRACKETS_COMPOSITION_ERROR;
	}
}

ExpressionEvaluator::IndexedOperand::IndexedOperand() : index(UINT64_MAX), operand(0.0)
{ }

ExpressionEvaluator::IndexedOperand::IndexedOperand(size_t index, OperandType operand)
	: index(index), operand(operand)
{}

ExpressionEvaluator::IndexedOperation::IndexedOperation(size_t index, Operation& op)
	: index(index), operation(&op)
{ }

void ExpressionEvaluator::evaluateLastHomogenousSequenceOfOperations(
	std::stack<IndexedOperand>& operands,
	std::stack<IndexedOperation>& operations
)
{
	// Evaluate expression Like: .... 5 a 6 a 7 a 8
	if (operations.empty())
	{
		throw INVALID_EXPRESSION_ERROR;
	}

	const Operation& firstHomogenousOperation = *(operations.top().operation);
	std::vector<IndexedOperation> homogenousOperations;
	homogenousOperations.push_back(operations.top());
	operations.pop();

	std::vector<IndexedOperand> homogenousOperands = { operands.top() };
	operands.pop();

	homogenousOperands.push_back(operands.top());
	operands.pop();

	while (!operations.empty() && 
		operations.top().operation->getPriority() == firstHomogenousOperation.getPriority() &&
		operations.top().operation->getIsLeftAssociative() == firstHomogenousOperation.getIsLeftAssociative())
	{
		homogenousOperations.push_back(operations.top());
		operations.pop();
		homogenousOperands.emplace_back(operands.top());
		operands.pop();
	}

	size_t resultIndex = homogenousOperands.back().index;

	bool isLeftAssociative = firstHomogenousOperation.getIsLeftAssociative();
	if (isLeftAssociative)
	{
		std::reverse(homogenousOperands.begin(), homogenousOperands.end());
		std::reverse(homogenousOperations.begin(), homogenousOperations.end());
	}

	OperandType result = homogenousOperands[0].operand;
	for (size_t i = 1; i < homogenousOperands.size(); ++i)
	{
		result = isLeftAssociative ?
			homogenousOperations[i - 1].operation->apply(result, homogenousOperands[i].operand) :
			homogenousOperations[i - 1].operation->apply(homogenousOperands[i].operand, result);
	}

	operands.push(IndexedOperand(resultIndex, result));
}

void ExpressionEvaluator::evaluateLastSubsequenceOfOperations(
	std::stack<IndexedOperand>& operands,
	std::stack<IndexedOperation>& operations,
	int openBracketIndex
)
{
	// Evaluate expression Like: .... 5 a 6 b 7 c 8
	std::stack<IndexedOperand> operandsReversedSuffix;
	while (!operands.empty() && (int)operands.top().index > openBracketIndex)
	{
		operandsReversedSuffix.push(operands.top());
		operands.pop();
	}

	if (operandsReversedSuffix.empty())
	{
		throw INVALID_EXPRESSION_ERROR;
	}

	std::stack<IndexedOperation> operationsReversedSuffix;
	while (!operations.empty() && (int)operations.top().index > openBracketIndex)
	{
		operationsReversedSuffix.push(operations.top());
		operations.pop();
	}

	if (operationsReversedSuffix.empty())
	{
		if (operandsReversedSuffix.size() == 1)
		{
			operands.push(operandsReversedSuffix.top());
			return;
		}

		throw INVALID_EXPRESSION_ERROR;
	}

	if (operandsReversedSuffix.size() != operationsReversedSuffix.size() + 1)
	{
		throw INVALID_EXPRESSION_ERROR;
	}


	std::stack<IndexedOperand> operandsSuffixEvaluationStack;
	std::stack<IndexedOperation> operationsSuffixEvaluationStack;
	operandsSuffixEvaluationStack.push(operandsReversedSuffix.top());
	operandsReversedSuffix.pop();

	while (!operationsReversedSuffix.empty())
	{
		IndexedOperation currentOperation = operationsReversedSuffix.top();
		operationsReversedSuffix.pop();
		IndexedOperand currentOperand = operandsReversedSuffix.top();
		operandsReversedSuffix.pop();

		while (!operationsSuffixEvaluationStack.empty() &&
			operationsSuffixEvaluationStack.top().operation->getPriority() >
			currentOperation.operation->getPriority()
			)
		{
			ExpressionEvaluator::evaluateLastHomogenousSequenceOfOperations(
				operandsSuffixEvaluationStack,
				operationsSuffixEvaluationStack
			);
		}

		operandsSuffixEvaluationStack.push(currentOperand);
		operationsSuffixEvaluationStack.push(currentOperation);
	}

	while (!operationsSuffixEvaluationStack.empty())
	{
		ExpressionEvaluator::evaluateLastHomogenousSequenceOfOperations(
			operandsSuffixEvaluationStack,
			operationsSuffixEvaluationStack
		);
	}

	if (operandsSuffixEvaluationStack.size() != 1 || !operationsSuffixEvaluationStack.empty())
	{
		std::cout << "8 " << operandsSuffixEvaluationStack.size() << " " << operationsSuffixEvaluationStack.size() << std::endl;
		throw INVALID_EXPRESSION_ERROR;
	}

	operands.push(operandsSuffixEvaluationStack.top());
}

void ExpressionEvaluator::checkItHasWhiteSpaceOnLeft(size_t index) const
{
	if (index > 0 && WHITESPACE.find(this->expression[index - 1]) == std::string::npos)
	{
		throw INVALID_EXPRESSION_ERROR;
	}
}

void ExpressionEvaluator::checkItHasWhiteSpaceOnRight(size_t index) const
{
	if (index + 1 < this->expression.length() && WHITESPACE.find(this->expression[index + 1]) == std::string::npos)
	{
		throw INVALID_EXPRESSION_ERROR;
	}
}

void ExpressionEvaluator::checkItIsSurroundedWithWhiteSpace(size_t index) const
{
	ExpressionEvaluator::checkItHasWhiteSpaceOnLeft(index);
	ExpressionEvaluator::checkItHasWhiteSpaceOnRight(index);
}

bool ExpressionEvaluator::isNumberPart(size_t index) const
{
	return ('0' <= this->expression[index] && this->expression[index] <= '9') || this->expression[index] == '-';
}

OperandType ExpressionEvaluator::readNumber(size_t& index) const
{
	bool sign = this->expression[index] == '-';
	if (sign && (
		index + 1 >= this->expression.length() ||
		(index + 1 < this->expression.length() && !this->isNumberPart(index + 1))))
	{
		throw std::runtime_error("Invalid number.");
	}
	index += sign;

	OperandType number = 0;
	while (this->isNumberPart(index))
	{
		number = number * 10 + (this->expression[index] - '0');
		++index;
	}

	return sign ? -number : number;
}
