//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define ERROR_SUCCESS 0
#define ERROR_INVALID_INPUT 1
#define ERROR_MEMORY_ALLOCATION_FAILED 2
#define ERROR_FILE_NOT_FOUND 3
#define ERROR_FILE_READ_FAILED 4
#define ERROR_FILE_WRITE_FAILED 5
#define ERROR_INVALID_OPERATION 6
#define ERROR_INVALID_ARGUMENT 7
#define ERROR_INVALID_STATE 8
#define ERROR_INVALID_DATA 9

#define ERROR_CODE_TO_MESSAGE_MAP { \
    { ERROR_SUCCESS, "Operation completed successfully." }, \
    { ERROR_INVALID_INPUT, "Invalid input provided." }, \
    { ERROR_MEMORY_ALLOCATION_FAILED, "Memory allocation failed." }, \
    { ERROR_FILE_NOT_FOUND, "File not found." }, \
    { ERROR_FILE_READ_FAILED, "File read failed." }, \
    { ERROR_FILE_WRITE_FAILED, "File write failed." }, \
    { ERROR_INVALID_OPERATION, "Invalid operation." }, \
    { ERROR_INVALID_ARGUMENT, "Invalid argument." }, \
    { ERROR_INVALID_STATE, "Invalid state." }, \
    { ERROR_INVALID_DATA, "Invalid data." } \
}

typedef struct {
    int errorCode;
    char* errorMessage;
} Error;

void InitializeError(Error* error) {
    error->errorCode = ERROR_SUCCESS;
    error->errorMessage = "Operation completed successfully.";
}

void SetErrorMessage(Error* error, int errorCode, char* errorMessage) {
    error->errorCode = errorCode;
    error->errorMessage = errorMessage;
}

char* GetErrorMessage(Error* error) {
    return error->errorMessage;
}

int GetErrorCode(Error* error) {
    return error->errorCode;
}

void HandleError(Error* error) {
    printf("Error: %s\n", GetErrorMessage(error));
    exit(1);
}

int main() {
    Error error;
    InitializeError(&error);

    FILE* file = fopen("data.txt", "r");
    if (file == NULL) {
        SetErrorMessage(&error, ERROR_FILE_NOT_FOUND, "File not found.");
        HandleError(&error);
    }

    char buffer[1024];
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        SetErrorMessage(&error, ERROR_FILE_READ_FAILED, "File read failed.");
        HandleError(&error);
    }

    printf("Data read from file: %s\n", buffer);

    fclose(file);
    return 0;
}