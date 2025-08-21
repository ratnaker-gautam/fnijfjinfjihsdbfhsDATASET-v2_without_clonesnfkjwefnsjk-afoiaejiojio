//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_LENGTH 32
#define MAX_BIN_LENGTH (MAX_NUM_LENGTH * 8)

typedef struct {
    char *decimal;
    char *binary;
} Number;

void add_number(Number *numbers, int *count, char *decimal, char *binary) {
    if (*count >= MAX_NUM_LENGTH) {
        printf("Error: Maximum number of conversions reached.\n");
        exit(1);
    }

    numbers[*count].decimal = strdup(decimal);
    numbers[*count].binary = strdup(binary);
    (*count)++;
}

void print_numbers(Number *numbers, int count) {
    printf("Decimal\tBinary\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\n", numbers[i].decimal, numbers[i].binary);
    }
}

int main() {
    int count = 0;
    Number numbers[MAX_NUM_LENGTH];

    char input[MAX_NUM_LENGTH];
    while (fgets(input, MAX_NUM_LENGTH, stdin)!= NULL) {
        char *endptr;
        long decimal = strtol(input, &endptr, 10);

        if (*endptr!= '\n') {
            printf("Error: Invalid input.\n");
            continue;
        }

        char binary[MAX_BIN_LENGTH];
        sprintf(binary, "%032lX", decimal);

        add_number(numbers, &count, input, binary);
    }

    print_numbers(numbers, count);

    return 0;
}