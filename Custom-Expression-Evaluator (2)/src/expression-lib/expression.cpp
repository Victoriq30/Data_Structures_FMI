#include <stack>

#include "expression.h"

#include "ExpressionEvaluator.h"

#include <string>


///
/// @brief Evaluates an expression.
///
/// @param expression
///   A null-terminated string that contains the expression.
/// @param ops
///   An input stream which contains the descriptions of all operations used in the expression.
///
/// @return The calculated value of the expression
///
/// 
double evaluate(const char* expression, std::istream& ops)
{
	try
	{
		return ExpressionEvaluator(expression, ops).evaluate();
	}
	catch (const std::exception& e)
	{
		throw incorrect_expression(e.what());
	}
}

bool isValid(const char* expression, std::istream& ops)
{
	try
	{
		ExpressionEvaluator(expression, ops).validate();
		return true;
	}
	catch (const std::exception&)
	{
		return false;
	}
}