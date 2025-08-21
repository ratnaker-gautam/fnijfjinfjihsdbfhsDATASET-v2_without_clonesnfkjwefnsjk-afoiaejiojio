//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUMBERS 100
#define BUFFER_SIZE 256

typedef enum {
    NORMAL,
    NEGATIVE,
    OVERFLOW
} Status;

typedef struct {
    int decimal;
    char hex[10];
    Status status;
} Number;

void convert_to_hex(Number* num) {
    // Handle negative number for conversion
    if (num->decimal < 0) {
        num->status = NEGATIVE;
        num->decimal = -num->decimal;
    } else {
        num->status = NORMAL;
    }
    sprintf(num->hex, "%X", num->decimal);
}

void print_hex_conversion(Number* num) {
    if (num->status == NEGATIVE) {
        printf("Converted: -%d in HEX is: %s\n", -num->decimal, num->hex);
    } else {
        printf("Converted: %d in HEX is: %s\n", num->decimal, num->hex);
    }
}

void input_numbers(Number* numbers, int* count) {
    char buffer[BUFFER_SIZE];

    while (*count < MAX_NUMBERS) {
        printf("Enter a decimal number (or type 'exit' to finish): ");

        if (!fgets(buffer, BUFFER_SIZE, stdin)) {
            perror("Error reading input");
            continue;
        }

        // Check if the user wants to exit
        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        int temp = atoi(buffer); // Convert string to integer

        // Check for overflow
        if (temp < 0 || temp > 2147483647) {
            printf("Overflow! Please enter a valid number.\n");
            continue;
        }

        // Store the number
        numbers[*count].decimal = temp;
        convert_to_hex(&numbers[*count]);
        (*count)++;
    }
}

void show_converted_numbers(Number* numbers, int count) {
    printf("\nPost-Apocalyptic Hexadecimal Conversion:\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        print_hex_conversion(&numbers[i]);
    }
}

int main() {
    // The world is in chaos, but a few brave souls want to convert numbers to hex.
    printf("=== Hexadecimal Converter in a Post-Apocalyptic World ===\n");

    Number numbers[MAX_NUMBERS];
    int count = 0;

    input_numbers(numbers, &count);

    if (count > 0) {
        show_converted_numbers(numbers, count);
    } else {
        printf("No valid numbers were entered. The wasteland remains empty.\n");
    }

    return 0;
}