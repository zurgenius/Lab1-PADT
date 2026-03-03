#ifndef __ALGEBRA_H_
#define __ALGEBRA_H_

typedef void (*BinaryOperationPtr)(const void*, const void*, void*);
typedef void (*UnaryOperationPtr)(const void*, void*);
typedef void (*SelfOperationPtr)(const void*);

typedef struct AlgebraOperators {
	size_t elemSize;
	BinaryOperationPtr addFn;
	BinaryOperationPtr multiplyFn;
	SelfOperationPtr printFn;
} AlgebraOperators;
#endif
