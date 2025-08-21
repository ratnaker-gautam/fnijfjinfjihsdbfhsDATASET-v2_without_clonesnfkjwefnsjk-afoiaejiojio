//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary
void decimal_to_binary(int decimal) {
    char binary[33]; // Maximum size of a 32-bit integer in binary form (32 bits + 1 for null terminator)
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0'; // Add null terminator
    printf("Binary representation: %s\n", binary);
}

// Function to convert binary to decimal
int binary_to_decimal(char binary[]) {
    int decimal = 0;
    int power = 0;
    int i = strlen(binary) - 1;
    while (i >= 0) {
        decimal += (binary[i] - '0') * pow(2, power);
        power++;
        i--;
    }
    return decimal;
}

int main() {
    int choice;
    do {
        printf("1. Decimal to Binary\n");
        printf("2. Binary to Decimal\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int decimal;
            printf("Enter a decimal number: ");
            scanf("%d", &decimal);
            decimal_to_binary(decimal);
            break;
        case 2:
            char binary[33];
            printf("Enter a binary number: ");
            scanf("%s", binary);
            int decimal_result = binary_to_decimal(binary);
            printf("Decimal representation: %d\n", decimal_result);
            break;
        case 3:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}