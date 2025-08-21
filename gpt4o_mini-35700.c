//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_SIZE 64

void convertToBinary(int num, char *binary) {
    for (int i = 0; i < 32; i++) {
        binary[31 - i] = (num & (1 << i)) ? '1' : '0';
    }
    binary[32] = '\0';
}

void displayBinary(int num) {
    char binary[33];
    convertToBinary(num, binary);
    printf("Binary Representation: %s\n", binary);
}

int isValidInput(const char *input) {
    int len = strlen(input);
    for (int i = 0; i < len; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid input found
        }
    }
    return 1; // Valid input
}

int main() {
    printf("Welcome, survivor. In this wasteland, we still have favor for numbers.\n");
    printf("Your task is to convert decimal numbers to binary. The knowledge is key to your survival!\n");

    while (1) {
        char input[MAX_INPUT_SIZE];
        printf("\nEnter a decimal number (or type 'exit' to leave): ");
        fgets(input, MAX_INPUT_SIZE, stdin);

        // Trim newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("You chose wisely. Farewell, wanderer.\n");
            break;
        }

        if (!isValidInput(input)) {
            printf("Invalid input! Only numbers allowed.\n");
            continue;
        }

        int number = atoi(input);
        displayBinary(number);
    }

    return 0;
}