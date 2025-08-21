//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100

// Function to check if the input string is a valid binary number
bool is_binary(char *input) {
    int i;
    for (i = 0; input[i]!= '\0'; i++) {
        if (input[i]!= '0' && input[i]!= '1') {
            return false;
        }
    }
    return true;
}

// Function to convert binary to decimal
int binary_to_decimal(char *binary) {
    int decimal = 0, i = 0;
    while (binary[i]!= '\0') {
        decimal += (binary[i] - '0') * pow(2, strlen(binary) - i - 1);
        i++;
    }
    return decimal;
}

// Function to convert decimal to binary
void decimal_to_binary(int decimal, char *binary) {
    int i = 0, remainder;
    while (decimal > 0) {
        remainder = decimal % 2;
        binary[i] = remainder + '0';
        i++;
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse_string(binary);
}

// Function to reverse a string
void reverse_string(char *string) {
    int i = 0, j = strlen(string) - 1;
    while (i < j) {
        char temp = string[i];
        string[i] = string[j];
        string[j] = temp;
        i++;
        j--;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    int choice, decimal;
    printf("Welcome to the Binary Converter!\n");
    while (true) {
        printf("\nEnter your choice:\n");
        printf("1. Binary to Decimal\n");
        printf("2. Decimal to Binary\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter a binary number: ");
            scanf("%s", input);
            if (is_binary(input)) {
                decimal = binary_to_decimal(input);
                printf("Decimal equivalent: %d\n", decimal);
            } else {
                printf("Invalid input. Please enter a valid binary number.\n");
            }
        } else if (choice == 2) {
            printf("Enter a decimal number: ");
            scanf("%d", &decimal);
            char binary[MAX_INPUT_LENGTH];
            sprintf(binary, "%d", decimal);
            decimal_to_binary(decimal, binary);
            printf("Binary equivalent: %s\n", binary);
        } else if (choice == 3) {
            exit(0);
        } else {
            printf("Invalid choice. Please enter a valid choice.\n");
        }
    }
    return 0;
}