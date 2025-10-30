# Target for the expression processing library
add_library(operations STATIC)



target_sources(
	operations
	PRIVATE
		"Operation.cpp"
		"Operation.h"
		"OperationAdd.cpp"
		"OperationAdd.h"
		"OperationDivide.cpp"
		"OperationDivide.h"
		"OperationMultiply.cpp"
		"OperationMultiply.h"
		"OperationRepository.cpp"
		"OperationRepository.h"
		"OperationSubtract.cpp"
		"OperationSubtract.h"
		"OperationDataCollector.cpp"
		"OperationDataCollector.h"


)