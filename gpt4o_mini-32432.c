//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 20

void display_menu();
void convert_to_hex(int number);
void convert_string_to_hex(const char *str);

int main() {
    int choice = 0;
    char input[MAX_INPUT_LENGTH];

    while (1) {
        display_menu();
        printf("Enter your choice (1-4): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        choice = atoi(input);

        switch (choice) {
            case 1: {
                printf("Enter an integer: ");
                fgets(input, MAX_INPUT_LENGTH, stdin);
                int number = atoi(input);
                convert_to_hex(number);
                break;
            }
            case 2: {
                printf("Enter a string: ");
                fgets(input, MAX_INPUT_LENGTH, stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                convert_string_to_hex(input);
                break;
            }
            case 3: {
                printf("Exiting the program. Goodbye!\n");
                exit(0);
                break;
            }
            default:
                printf("Invalid choice. Please select again.\n");
                break;
        }
    }

    return 0;
}

void display_menu() {
    printf("\n*** Hexadecimal Converter ***\n");
    printf("1. Convert integer to hexadecimal\n");
    printf("2. Convert string to hexadecimal\n");
    printf("3. Exit\n");
}

void convert_to_hex(int number) {
    printf("The hexadecimal representation of %d is: %X\n", number, number);
}

void convert_string_to_hex(const char *str) {
    printf("The hexadecimal representation of the string \"%s\" is: ", str);
    for (size_t i = 0; i < strlen(str); i++) {
        printf("%02X ", (unsigned char) str[i]);
    }
    printf("\n");
}

void hex_to_string(const char *hex_str) {
    char *endptr;
    long val;

    printf("The ASCII characters for the hexadecimal string \"%s\" are: ", hex_str);
    char *ptr = (char *)hex_str;
    while (*ptr) {
        val = strtol(ptr, &endptr, 16);
        if (endptr == ptr) {
            break; // No conversion
        }
        printf("%c", (char)val);
        ptr = endptr;
    }
    printf("\n");
}

void ask_for_hex_conversion() {
    char hex_input[MAX_INPUT_LENGTH];

    printf("Enter a hexadecimal string to convert to ASCII: ");
    fgets(hex_input, MAX_INPUT_LENGTH, stdin);
    hex_input[strcspn(hex_input, "\n")] = 0; // Remove newline character
    hex_to_string(hex_input);
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}