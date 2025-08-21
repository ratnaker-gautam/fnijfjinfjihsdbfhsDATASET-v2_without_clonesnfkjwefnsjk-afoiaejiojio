//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_SIZE 32

bool is_valid_binary_num(char *binary_num) {
    int i = 0;
    while (binary_num[i]!= '\0') {
        if (!isdigit(binary_num[i]) && binary_num[i]!= '0' && binary_num[i]!= '1') {
            return false;
        }
        i++;
    }
    return true;
}

void convert_binary_to_decimal(char *binary_num, int *decimal_num) {
    int i = 0;
    int num_size = strlen(binary_num);
    int decimal_value = 0;
    while (i < num_size) {
        if (binary_num[i] == '1') {
            decimal_value += pow(2, num_size - 1 - i);
        }
        i++;
    }
    *decimal_num = decimal_value;
}

void convert_decimal_to_binary(int decimal_num, char *binary_num) {
    int i = 0;
    int num_size = 0;
    while (decimal_num > 0) {
        if (decimal_num % 2 == 1) {
            binary_num[num_size++] = '1';
        } else {
            binary_num[num_size++] = '0';
        }
        decimal_num /= 2;
    }
    binary_num[num_size] = '\0';
    reverse_string(binary_num);
}

void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char binary_num[MAX_NUM_SIZE];
    int decimal_num;
    printf("Enter a binary number: ");
    fgets(binary_num, MAX_NUM_SIZE, stdin);
    if (is_valid_binary_num(binary_num)) {
        convert_binary_to_decimal(binary_num, &decimal_num);
        printf("Decimal equivalent: %d\n", decimal_num);
        char decimal_binary[MAX_LINE_LENGTH];
        sprintf(decimal_binary, "%d", decimal_num);
        convert_decimal_to_binary(atoi(decimal_binary), binary_num);
        printf("Binary equivalent: %s\n", binary_num);
    } else {
        printf("Invalid binary number\n");
    }
    return 0;
}