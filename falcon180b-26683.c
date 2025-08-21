//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100000

char input[MAX_SIZE];
int length;

void read_input() {
    printf("Enter the binary number: ");
    fgets(input, MAX_SIZE, stdin);
    length = strlen(input);
}

int is_binary(char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        if (str[i]!= '0' && str[i]!= '1') {
            return 0;
        }
    }
    return 1;
}

void convert_binary_to_decimal() {
    int decimal = 0;
    int power = 0;
    int i;
    for (i = length - 1; i >= 0; i--) {
        decimal += (input[i] - '0') * (int)pow(2, power);
        power++;
    }
    printf("The decimal equivalent is: %d\n", decimal);
}

void convert_decimal_to_binary() {
    char binary[MAX_SIZE];
    int i;
    for (i = 0; i < length; i++) {
        binary[i] = '0';
    }
    int decimal = 0;
    int power = 0;
    for (i = 0; i < length; i++) {
        decimal += (input[i] - '0') * (int)pow(2, length - 1 - i);
    }
    while (decimal > 0) {
        binary[power] = (decimal % 2) + '0';
        decimal /= 2;
        power++;
    }
    for (i = 0; i < length; i++) {
        printf("%c", binary[i]);
    }
    printf("\n");
}

int main() {
    read_input();
    if (is_binary(input)) {
        convert_binary_to_decimal();
    } else {
        printf("Invalid input. Please enter a binary number.\n");
    }
    return 0;
}