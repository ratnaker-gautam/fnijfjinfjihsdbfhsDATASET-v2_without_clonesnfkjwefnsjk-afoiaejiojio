//GEMINI-pro DATASET v1.0 Category: Hexadecimal Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEX_DIGITS 16
#define MAX_INT_SIZE 32

// Function to convert a hexadecimal string to an integer
int hex_to_int(char *hex_string) {
    int len = strlen(hex_string);
    int i, j;
    int result = 0;

    // Check for invalid hex string
    for (i = 0; i < len; i++) {
        if (!((hex_string[i] >= '0' && hex_string[i] <= '9') ||
              (hex_string[i] >= 'a' && hex_string[i] <= 'f') ||
              (hex_string[i] >= 'A' && hex_string[i] <= 'F'))) {
            return -1;
        }
    }

    // Convert each hex digit to its corresponding integer value
    for (i = len - 1, j = 0; i >= 0; i--, j++) {
        int digit;
        if (hex_string[i] >= '0' && hex_string[i] <= '9') {
            digit = hex_string[i] - '0';
        } else if (hex_string[i] >= 'a' && hex_string[i] <= 'f') {
            digit = hex_string[i] - 'a' + 10;
        } else {
            digit = hex_string[i] - 'A' + 10;
        }

        result += digit << (4 * j);
    }

    return result;
}

// Function to convert an integer to a hexadecimal string
char *int_to_hex(int num) {
    int i, j;
    char *hex_string;

    // Check for negative numbers
    if (num < 0) {
        return NULL;
    }

    // Allocate memory for the hex string
    hex_string = malloc(MAX_HEX_DIGITS + 1);
    if (hex_string == NULL) {
        return NULL;
    }

    // Convert the integer to a hex string
    for (i = MAX_HEX_DIGITS - 1, j = 0; i >= 0; i--, j++) {
        int digit = (num >> (4 * j)) & 0xf;
        if (digit < 10) {
            hex_string[i] = digit + '0';
        } else {
            hex_string[i] = digit - 10 + 'a';
        }
    }

    hex_string[MAX_HEX_DIGITS] = '\0';

    return hex_string;
}

// Function to print the usage of the program
void print_usage() {
    printf("Usage: hex_converter [option] [value]\n");
    printf("Options:\n");
    printf("  -h  Print this help message\n");
    printf("  -i  Convert a hexadecimal string to an integer\n");
    printf("  -x  Convert an integer to a hexadecimal string\n");
}

// Main function
int main(int argc, char *argv[]) {
    int i;
    int option;
    char *hex_string;
    int num;

    // Parse the command line arguments
    while ((option = getopt(argc, argv, "hix")) != -1) {
        switch (option) {
            case 'h':
                print_usage();
                return 0;
            case 'i':
                if (argc != 3) {
                    printf("Error: Invalid number of arguments\n");
                    return 1;
                }
                hex_string = argv[2];
                num = hex_to_int(hex_string);
                if (num == -1) {
                    printf("Error: Invalid hexadecimal string\n");
                    return 1;
                }
                printf("Integer value: %d\n", num);
                break;
            case 'x':
                if (argc != 3) {
                    printf("Error: Invalid number of arguments\n");
                    return 1;
                }
                num = atoi(argv[2]);
                hex_string = int_to_hex(num);
                if (hex_string == NULL) {
                    printf("Error: Invalid integer value\n");
                    return 1;
                }
                printf("Hexadecimal string: %s\n", hex_string);
                free(hex_string);
                break;
            default:
                print_usage();
                return 1;
        }
    }

    return 0;
}