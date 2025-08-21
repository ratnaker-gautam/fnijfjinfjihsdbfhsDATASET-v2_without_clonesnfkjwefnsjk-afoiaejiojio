//Falcon-180B DATASET v1.0 Category: Error handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 10
#define ERROR_MSG_LEN 80

typedef struct {
    char *msg;
    int line_num;
} error_t;

error_t errors[MAX_ERRORS];
int num_errors = 0;

void add_error(char *msg, int line_num) {
    if (num_errors >= MAX_ERRORS) {
        printf("Error: Too many errors!\n");
        exit(1);
    }
    errors[num_errors].msg = strdup(msg);
    errors[num_errors].line_num = line_num;
    num_errors++;
}

void print_errors() {
    if (num_errors == 0) {
        printf("No errors found.\n");
    } else {
        printf("Found %d errors:\n", num_errors);
        for (int i = 0; i < num_errors; i++) {
            printf("Line %d: %s\n", errors[i].line_num, errors[i].msg);
        }
    }
}

int main() {
    int x = 10;
    char *ptr = (char *)&x;
    int i;

    // Test integer overflow
    for (i = 0; i < 1000000; i++) {
        x += 1;
    }

    // Test pointer arithmetic
    for (i = 0; i < 1000000; i++) {
        ptr += 1;
    }

    // Test division by zero
    int y = 0;
    int z = x / y;

    // Test null pointer dereference
    char *str = NULL;
    printf("%s\n", str);

    // Test array out of bounds
    char arr[10];
    arr[15] = 'a';

    print_errors();

    return 0;
}