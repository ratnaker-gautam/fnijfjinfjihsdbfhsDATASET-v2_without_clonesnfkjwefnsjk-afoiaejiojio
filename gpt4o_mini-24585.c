//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Function to convert decimal to binary
void convertToBinary(int num) {
    if (num == 0) {
        printf("Binary: 0\n");
        return;
    }

    int binary[32];
    int index = 0;

    // Loop to divide the number by 2 and store remainders
    while (num > 0) {
        binary[index] = num % 2;
        num = num / 2;
        index++;
    }

    // Print binary in reverse order as we collect it in reverse
    printf("Binary: ");
    for (int i = index - 1; i >= 0; i--) {
        printf("%d", binary[i]);
    }
    printf("\n");
}

// Function to display the menu
void displayMenu() {
    printf("\n--- Decimal to Binary Converter ---\n");
    printf("1. Convert a Decimal Number\n");
    printf("2. Convert Multiple Numbers\n");
    printf("3. Exit\n");
    printf("Select an option (1-3): ");
}

int main() {
    int choice, number;
    char buffer[100];

    do {
        displayMenu();
        fgets(buffer, sizeof(buffer), stdin);
        choice = atoi(buffer); // Get user choice

        switch (choice) {
            case 1:
                printf("Enter a decimal number: ");
                fgets(buffer, sizeof(buffer), stdin);
                number = atoi(buffer);
                convertToBinary(number);
                break;

            case 2:
                printf("Enter the number of decimal numbers you want to convert: ");
                fgets(buffer, sizeof(buffer), stdin);
                int count = atoi(buffer);

                for (int i = 0; i < count; i++) {
                    printf("Enter decimal number %d: ", i + 1);
                    fgets(buffer, sizeof(buffer), stdin);
                    number = atoi(buffer);
                    convertToBinary(number);
                }
                break;

            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}