# Target for the expression processing library
add_library(expression-lib STATIC)
add_subdirectory("operations")
target_link_libraries(
	expression-lib
	PRIVATE
		operations
)
target_sources(
	expression-lib
	PRIVATE
		"expression.cpp"
		"expression.h"
		"ExpressionEvaluator.cpp"
		"ExpressionEvaluator.h"
	
	


)