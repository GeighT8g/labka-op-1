#ifndef CONTEXT_H
#define CONTEXT_H

#include <stdint.h>

typedef enum {
    BASE_BINARY = 2,
    BASE_DECIMAL = 10,
    BASE_HEX = 16
} NumberBase;

typedef enum {
    ERROR_NONE,
    ERROR_NULL_INPUT,
    ERROR_INVALID_CHARS,
    ERROR_OUT_OF_RANGE,
    ERROR_MEMORY_ALLOC
} ErrorCode;

typedef struct {
    char *inputValue;
    char *outputValue;
    NumberBase sourceBase;
    NumberBase targetBase;
    ErrorCode errorCode;
    char *errorMessage;
} AppContext;

#endif /* CONTEXT_H */
