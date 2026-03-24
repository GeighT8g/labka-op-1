#include "entrypoint.h"
#include "logic.h"

#include <stdlib.h>
#include <string.h>

 void applyError(AppContext *context, ErrorCode code) {
    const char *desc = getErrorDescription(code, context->sourceBase);
    setContextError(context, code, desc);
}

 void applyResult(AppContext *context, char *result) {
    if (context->outputValue != NULL) {
        free(context->outputValue);
    }
    context->outputValue = result;
    context->errorCode = ERROR_NONE;
}

void processConversion(AppContext *context) {
    char *output = NULL;
    ErrorCode err;
    if (context != NULL) {
        clearContext(context);
        err = validateInput(context->inputValue, context->sourceBase);
        if (err == ERROR_NONE) {
            err = convertNumber(context->inputValue, context->sourceBase,
                context->targetBase, &output);
        }
        if (err == ERROR_NONE) {
            applyResult(context, output);
        } else {
            free(output);
            applyError(context, err);
        }
    }
}

void swapContextBases(AppContext *context) {
    NumberBase tmp;
    char *tmpInput;
    if (context != NULL) {
        tmp = context->sourceBase;
        context->sourceBase = context->targetBase;
        context->targetBase = tmp;

        tmpInput = context->inputValue;
        context->inputValue = NULL;
        if (context->outputValue != NULL) {
            context->inputValue = (char *)malloc(strlen(context->outputValue) + 1);
            if (context->inputValue != NULL) {
                strcpy(context->inputValue, context->outputValue);
            }
        }
        free(tmpInput);

        free(context->outputValue);
        context->outputValue = NULL;
        context->errorCode = ERROR_NONE;
    }
}
