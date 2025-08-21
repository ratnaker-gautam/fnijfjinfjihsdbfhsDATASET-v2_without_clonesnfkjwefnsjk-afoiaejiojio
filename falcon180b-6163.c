//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_SIZE 33

int is_valid_binary(char *binary_str);
int get_decimal_value(char *binary_str);
void print_binary_table();

int main() {
    char binary_str[MAX_NUM_SIZE];
    int decimal_value;

    printf("Enter a binary number: ");
    fgets(binary_str, MAX_NUM_SIZE, stdin);

    if (is_valid_binary(binary_str)) {
        decimal_value = get_decimal_value(binary_str);
        printf("Decimal value: %d\n", decimal_value);
    } else {
        printf("Invalid binary number.\n");
    }

    return 0;
}

int is_valid_binary(char *binary_str) {
    int i;
    for (i = 0; i < strlen(binary_str); i++) {
        if (!isdigit(binary_str[i]) && binary_str[i]!= '0' && binary_str[i]!= '1') {
            return 0;
        }
    }
    return 1;
}

int get_decimal_value(char *binary_str) {
    int decimal_value = 0;
    int power = 0;

    for (int i = strlen(binary_str) - 1; i >= 0; i--) {
        if (binary_str[i] == '1') {
            decimal_value += pow(2, power);
        }
        power++;
    }

    return decimal_value;
}

void print_binary_table() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < 10; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < 10; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < 10; i++) {
        printf("%d ", i);
    }
    printf("\n");
}