//Falcon-180B DATASET v1.0 Category: Error handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERR_MSG_LEN 1024
#define ERR_MSG_PREFIX "ERROR: "
#define ERR_CODE_PREFIX "ERR-"

typedef struct {
    char msg[MAX_ERR_MSG_LEN];
    int code;
} ErrMsg;

ErrMsg* create_err_msg(int code, const char* msg) {
    ErrMsg* err_msg = (ErrMsg*)malloc(sizeof(ErrMsg));
    if (err_msg == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    sprintf(err_msg->msg, "%s%d: %s", ERR_MSG_PREFIX, code, msg);
    err_msg->code = code;
    return err_msg;
}

void print_err_msg(ErrMsg* err_msg) {
    printf("%s", err_msg->msg);
}

void free_err_msg(ErrMsg* err_msg) {
    free(err_msg);
}

int main() {
    ErrMsg* err_msg = NULL;

    // Test error message creation
    err_msg = create_err_msg(123, "Test error message");
    if (err_msg == NULL) {
        fprintf(stderr, "Error creating error message\n");
        exit(1);
    }
    print_err_msg(err_msg);

    // Test error message freeing
    free_err_msg(err_msg);
    err_msg = NULL;

    // Test error message creation with NULL msg parameter
    err_msg = create_err_msg(456, NULL);
    if (err_msg == NULL) {
        fprintf(stderr, "Error creating error message\n");
        exit(1);
    }
    print_err_msg(err_msg);

    // Test error message freeing again
    free_err_msg(err_msg);
    err_msg = NULL;

    return 0;
}