//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Hello, welcome to the Binary Converter Extravaganza!\n\n");
    printf("Let's transform numbers into their binary counterparts and back, shall we?\n\n");

    int choice;
    do {
        printf("Choose your adventure:\n");
        printf("(1) Decimal to Binary\n(2) Binary to Decimal\n(3) Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                decimalToBinary();
                break;
            case 2:
                binaryToDecimal();
                break;
            case 3:
                printf("Farewell, fellow number enthusiast! Until next time!\n");
                break;
            default:
                printf("Oops, not a valid choice. Let's try again.\n\n");
        }
    } while (choice != 3);

    return 0;
}

void decimalToBinary() {
    printf("\nDecimal to Binary Converter engaged!\n");
    int decimalNumber;
    printf("Enter your decimal number: ");
    scanf("%d", &decimalNumber);

    int binaryNumber[32];
    int index = 0;
    while (decimalNumber > 0) {
        binaryNumber[index++] = decimalNumber % 2;
        decimalNumber /= 2;
    }

    printf("Binary representation: ");
    for (int i = index - 1; i >= 0; i--) {
        printf("%d", binaryNumber[i]);
    }
    printf("\n\n");
}

void binaryToDecimal() {
    printf("\nBinary to Decimal Converter activated!\n");
    char binaryString[33];
    printf("Enter your binary number (up to 32 bits): ");
    scanf("%s", binaryString);

    int decimalNumber = 0;
    int length = strlen(binaryString);
    for (int i = 0; i < length; i++) {
        decimalNumber += (binaryString[i] - '0') * (1 << (length - 1 - i));
    }

    printf("Decimal representation: %d\n\n", decimalNumber);
}