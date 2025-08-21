//Falcon-180B DATASET v1.0 Category: Error handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 100
#define ERROR_MSG_LEN 256

typedef struct {
    char *error_msg;
    int error_code;
} Error;

static Error errors[MAX_ERRORS] = {0};

void add_error(const char *error_msg, int error_code)
{
    int i;
    for (i = 0; i < MAX_ERRORS; i++) {
        if (errors[i].error_msg == NULL) {
            errors[i].error_msg = strdup(error_msg);
            errors[i].error_code = error_code;
            break;
        }
    }
}

void print_errors()
{
    int i;
    for (i = 0; i < MAX_ERRORS; i++) {
        if (errors[i].error_msg!= NULL) {
            printf("%d: %s\n", errors[i].error_code, errors[i].error_msg);
        }
    }
}

int main()
{
    int num1, num2;
    char input[ERROR_MSG_LEN];

    num1 = 10;
    num2 = 0;

    if (num2 == 0) {
        add_error("Cannot divide by zero", 1);
    } else {
        int result = num1 / num2;
        printf("Result: %d\n", result);
    }

    printf("Enter an integer: ");
    fgets(input, ERROR_MSG_LEN, stdin);
    num1 = atoi(input);

    if (num1 < 0) {
        add_error("Invalid input", 2);
    } else {
        printf("You entered: %d\n", num1);
    }

    print_errors();

    return 0;
}