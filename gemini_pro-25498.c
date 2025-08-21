//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    SUCCESS = 0,
    FAILURE = 1
} ErrorStatus;

typedef struct {
    ErrorStatus status;
    char* message;
} Error;

Error* create_error(ErrorStatus status, char* message) {
    Error* error = malloc(sizeof(Error));
    if (error == NULL) {
        return NULL;
    }
    error->status = status;
    error->message = strdup(message);
    return error;
}

void destroy_error(Error* error) {
    if (error == NULL) {
        return;
    }
    free(error->message);
    free(error);
}

char* error_message(Error* error) {
    if (error == NULL) {
        return NULL;
    }
    return error->message;
}

ErrorStatus error_status(Error* error) {
    if (error == NULL) {
        return FAILURE;
    }
    return error->status;
}

int main() {
    Error* error = create_error(SUCCESS, "The operation was successful.");
    if (error_status(error) == SUCCESS) {
        printf("The operation was successful.\n");
    } else {
        printf("The operation failed: %s\n", error_message(error));
    }
    destroy_error(error);
    return 0;
}