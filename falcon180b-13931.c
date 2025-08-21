//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000
#define MAX_OUTPUT_SIZE 1000

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    reverse(binary);
}

// Function to convert binary to decimal
int binaryToDecimal(char *binary) {
    int decimal = 0;
    int power = 0;
    while (*binary!= '\0') {
        decimal += (*binary - '0') * pow(2, power);
        power++;
        binary++;
    }
    return decimal;
}

// Function to reverse a string
void reverse(char *str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    int choice;
    char input[MAX_INPUT_SIZE];
    char output[MAX_OUTPUT_SIZE];

    do {
        printf("\nEnter your choice:\n");
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter a decimal number: ");
                scanf("%s", input);
                decimalToBinary(atoi(input), output);
                printf("The binary representation is: %s\n", output);
                break;
            case 2:
                printf("Enter a binary number: ");
                scanf("%s", input);
                printf("The decimal representation is: %d\n", binaryToDecimal(input));
                break;
            case 3:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}