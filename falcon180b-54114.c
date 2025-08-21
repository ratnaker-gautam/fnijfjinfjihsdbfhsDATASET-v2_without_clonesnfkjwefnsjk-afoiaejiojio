//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary
void decimal_to_binary(int decimal) {
    char binary[33]; // Maximum 32 bits + null terminator
    int i = 0;
    while (decimal > 0) {
        binary[i++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    binary[i] = '\0';
    printf("Binary: %s\n", binary);
}

// Function to convert binary to decimal
int binary_to_decimal(char* binary) {
    int decimal = 0, power = 0;
    while (*binary) {
        if (*binary == '1') {
            decimal += pow(2, power);
        }
        power++;
        binary++;
    }
    return decimal;
}

int main() {
    int choice, decimal;

    // Print medieval-style menu
    printf("Choose thy path:\n");
    printf("1. Convert decimal to binary\n");
    printf("2. Convert binary to decimal\n");
    printf("3. Quit\n");

    // Get user choice
    scanf("%d", &choice);

    // Perform conversion based on user choice
    switch (choice) {
        case 1:
            // Get decimal number from user
            printf("Enter a decimal number: ");
            scanf("%d", &decimal);

            // Convert decimal to binary
            decimal_to_binary(decimal);

            break;
        case 2:
            // Get binary number from user
            char binary_str[33];
            printf("Enter a binary number: ");
            scanf("%s", binary_str);

            // Convert binary to decimal
            decimal = binary_to_decimal(binary_str);

            printf("Decimal: %d\n", decimal);

            break;
        case 3:
            printf("Farewell, noble programmer.\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
    }

    return 0;
}