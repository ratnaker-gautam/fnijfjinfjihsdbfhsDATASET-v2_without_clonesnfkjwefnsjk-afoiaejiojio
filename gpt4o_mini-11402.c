//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert decimal to hexadecimal
void decimalToHexadecimal(int decimal, char *hex) {
    sprintf(hex, "%X", decimal);
}

// Function to read decimal numbers from the user
void readDecimalNumbers(int *numbers, int *count) {
    char input[256];
    printf("Enter decimal numbers separated by spaces (type 'done' when finished):\n");
    
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, "done\n") == 0) {
            break;
        }
        
        char *token = strtok(input, " ");
        while (token != NULL) {
            numbers[*count] = atoi(token);
            (*count)++;
            token = strtok(NULL, " ");
        }
    }
}

// Function to display hexadecimal numbers
void displayHexadecimalNumbers(int *numbers, int count) {
    char hex[20];
    printf("\nDecimal to Hexadecimal Conversion:\n");
    printf("| Decimal | Hexadecimal |\n");
    printf("|---------|--------------|\n");
    
    for (int i = 0; i < count; i++) {
        decimalToHexadecimal(numbers[i], hex);
        printf("| %7d | %12s |\n", numbers[i], hex);
    }
}

int main() {
    int *numbers;
    int count = 0;
    int capacity = 10;
    
    // Dynamic memory allocation for numbers
    numbers = (int *)malloc(capacity * sizeof(int));
    if (numbers == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }
    
    readDecimalNumbers(numbers, &count);
    
    // Resize the array if more than initial capacity
    if (count > capacity) {
        numbers = (int *)realloc(numbers, count * sizeof(int));
        if (numbers == NULL) {
            fprintf(stderr, "Memory reallocation failed\n");
            free(numbers);
            return EXIT_FAILURE;
        }
    }
    
    displayHexadecimalNumbers(numbers, count);
    
    // Free allocated memory
    free(numbers);
    return EXIT_SUCCESS;
}