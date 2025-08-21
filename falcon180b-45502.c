//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LENGTH 32

int main() {
    char input_line[MAX_LINE_LENGTH];
    char input_num[MAX_NUM_LENGTH];
    int num_length;
    int i;
    int j;
    int k;
    int base;
    int num_value;
    int sign;

    printf("Enter a binary number: ");
    fgets(input_line, MAX_LINE_LENGTH, stdin);

    i = 0;
    while (input_line[i]!= '\n') {
        if (!isdigit(input_line[i])) {
            printf("Invalid input. Please enter a binary number.\n");
            return 1;
        }
        i++;
    }

    strcpy(input_num, input_line);
    num_length = strlen(input_num);

    if (num_length == 0) {
        printf("Invalid input. Please enter a binary number.\n");
        return 1;
    }

    if (input_num[0] == '-') {
        sign = -1;
        i++;
    } else {
        sign = 1;
    }

    for (j = i; j < num_length; j++) {
        if (!isdigit(input_num[j])) {
            printf("Invalid input. Please enter a binary number.\n");
            return 1;
        }
    }

    num_value = 0;
    base = 1;

    for (k = num_length - 1; k >= 0; k--) {
        if (input_num[k] == '1') {
            num_value += base;
        }
        base *= 2;
    }

    num_value *= sign;

    printf("Decimal value: %d\n", num_value);

    return 0;
}