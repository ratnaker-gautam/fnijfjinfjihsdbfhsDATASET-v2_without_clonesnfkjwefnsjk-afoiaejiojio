//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: complete
#include <stdio.h>
#include <stdlib.h>

void printHexadecimal(int decimal) {
    // Buffer for hexadecimal representation
    char hex[9];
    snprintf(hex, sizeof(hex), "%X", decimal);
    printf("Hexadecimal representation: %s\n", hex);
}

int main() {
    int decimal;
    char buffer[100];
    char choice;

    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("You can convert any decimal integer to its hexadecimal representation.\n");
    printf("Enter 'q' to exit the program at any time.\n");

    while (1) {
        printf("\nPlease enter a decimal number: ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            fprintf(stderr, "Error reading input.\n");
            exit(1);
        }
        
        // Check for exit condition
        if (buffer[0] == 'q' || buffer[0] == 'Q') {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Validate input
        char *endptr;
        decimal = strtol(buffer, &endptr, 10);
        if (endptr == buffer || *endptr != '\n') {
            printf("Invalid input! Please enter a valid decimal integer.\n");
            continue;
        }

        // Print the hexadecimal representation
        printHexadecimal(decimal);
        
        // Prompt for continuation
        while (1) {
            printf("Would you like to convert another number? (y/n): ");
            choice = getchar();
            while (getchar() != '\n'); // clear the input buffer
            
            if (choice == 'y' || choice == 'Y') {
                break;
            } else if (choice == 'n' || choice == 'N') {
                printf("Exiting the program. Goodbye!\n");
                return 0;
            } else {
                printf("Invalid choice! Please enter 'y' or 'n'.\n");
            }
        }
    }

    return 0;
}