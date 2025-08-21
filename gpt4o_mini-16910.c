//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: lively
#include <stdio.h>  // For standard input and output functions
#include <stdlib.h> // For exit() function
#include <string.h> // For string manipulation functions

void print_welcome_message() {
    printf("\n🎉 Welcome to the Decimal to Hexadecimal Converter! 🎉\n");
    printf("✨ This program will help you transform your decimal numbers into sparkling hexadecimal! ✨\n");
    printf("🚀 Let's embark on this exciting journey through numbers! 🚀\n");
}

void print_exit_message() {
    printf("🌟 Thank you for using the Decimal to Hexadecimal Converter! 🌟\n");
    printf("🥳 Until next time, happy coding! 🥳\n");
}

void convert_and_display_hexadecimal(int decimal_number) {
    // Buffer to hold the hexadecimal string, with a size that's sufficient
    char hex_string[20];
    
    // A function to convert decimal to hexadecimal and store it in hex_string
    sprintf(hex_string, "%X", decimal_number);

    printf("\n🌈 Your Decimal Number: %d\n", decimal_number);
    printf("💫 Its Hexadecimal Equivalent: %s\n\n", hex_string);
}

int main() {
    int decimal_number;
    char input_buffer[100];

    print_welcome_message();

    while (1) {
        printf("🔢 Enter a decimal number (or type 'exit' to quit): ");
        fgets(input_buffer, sizeof(input_buffer), stdin);
        
        // Check for "exit" to quit the program
        if (strncmp(input_buffer, "exit", 4) == 0) {
            print_exit_message();
            break;
        }

        // Convert the input from string to integer
        decimal_number = atoi(input_buffer);

        // Check if the conversion resulted in a valid number
        if (decimal_number == 0 && input_buffer[0] != '0') {
            printf("❌ Oops! That doesn't seem to be a valid decimal number. Please try again! ❌\n");
        } else {
            convert_and_display_hexadecimal(decimal_number);
        }
    }

    return 0;
}