//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printHex(char *str);
char *decToHex(int num);
int isValidInput(char *input);
void convertAndDisplay(char *input, int choice);
void displayMenu();

int main() {
    char input[20];
    int choice;

    while (1) {
        displayMenu();
        printf("Select an option (1-3): ");
        fgets(input, sizeof(input), stdin);
        choice = atoi(input);

        if (choice == 3) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        printf("Enter a number: ");
        fgets(input, sizeof(input), stdin);

        if (isValidInput(input)) {
            convertAndDisplay(input, choice);
        } else {
            printf("Invalid input! Please enter a valid integer.\n");
        }
    }

    return 0;
}

void displayMenu() {
    printf("\n***** C Hexadecimal Converter *****\n");
    printf("1. Convert Decimal to Hexadecimal\n");
    printf("2. Print Hexadecimal Value as Characters\n");
    printf("3. Exit\n");
}

int isValidInput(char *input) {
    for (int i = 0; i < strlen(input) - 1; i++) { // -1 to ignore newline
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid input
        }
    }
    return 1; // Valid input
}

void convertAndDisplay(char *input, int choice) {
    int number = atoi(input);
    
    switch (choice) {
        case 1:
            printf("Decimal: %d => Hexadecimal: %s\n", number, decToHex(number));
            break;
        case 2:
            printHex(input);
            break;
        default:
            printf("Invalid option chosen. Please try again.\n");
    }
}

char *decToHex(int num) {
    static char hex[20];
    int i = 0;

    if (num == 0) {
        strcpy(hex, "0");
        return hex;
    }

    while (num != 0) {
        int temp = num % 16;
        if (temp < 10) {
            hex[i++] = temp + '0';
        } else {
            hex[i++] = temp - 10 + 'A';
        }
        num /= 16;
    }
    
    hex[i] = '\0';
    
    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char temp = hex[j];
        hex[j] = hex[i-j-1];
        hex[i-j-1] = temp;
    }

    return hex;
}

void printHex(char *str) {
    printf("Hexadecimal representation of each character:\n");
    for (int i = 0; i < strlen(str) - 1; i++) { // -1 to ignore newline
        printf("'%c' -> 0x%X\n", str[i], (unsigned char)str[i]);
    }
}