//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

int main() {
    char input[MAX_INPUT_LENGTH];
    int decimal = 0, binary[100], i = 0, j = 0;
    char choice;

    printf("Enter a decimal number (up to 100 digits): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character from input

    if (strlen(input) > MAX_INPUT_LENGTH) {
        printf("Error: Input is too long.\n");
        return 1;
    }

    for (i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            printf("Error: Input must be a decimal number.\n");
            return 1;
        }
    }

    decimal = atoi(input);

    for (i = 0; i < 100; i++) {
        binary[i] = 0;
    }

    while (decimal > 0) {
        binary[i] = decimal % 2;
        decimal /= 2;
        i++;
    }

    printf("Binary representation: ");

    for (j = i - 1; j >= 0; j--) {
        printf("%d", binary[j]);
    }

    printf("\n");

    printf("Would you like to convert another number? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        main();
    } else {
        return 0;
    }
}