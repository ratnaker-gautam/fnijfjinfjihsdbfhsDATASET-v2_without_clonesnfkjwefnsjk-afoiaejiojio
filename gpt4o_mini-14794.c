//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_hex(int num) {
    printf("%d in hexadecimal is: 0x%X\n", num, num);
}

void detective_inquiry() {
    char input[100];
    char *endptr;
    long num;

    printf("Good day! I trust you're in pursuit of knowledge today.\n");
    printf("Pray, provide a number, and I shall reveal its hexadecimal form.\n");
    
    while (1) {
        printf("Input a number (or type 'exit' to leave): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the trailing newline character
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Returning to the shadows of Baker Street...\n");
            break;
        }

        num = strtol(input, &endptr, 10);
        
        // Check for errors in conversion
        if (endptr == input || *endptr != '\0') {
            printf("Alas, that was not a number. Please offer a valid integer.\n");
            continue;
        }

        print_hex((int)num);
    }
}

void display_instructions() {
    printf("=========================================\n");
    printf("Welcome to the Hexadecimal Converter!\n");
    printf("=========================================\n");
    printf("Instructions:\n");
    printf("1. Enter a decimal integer to see its hexadecimal equivalent.\n");
    printf("2. Type 'exit' to gracefully part ways.\n");
    printf("3. Invalid entries will prompt for a re-entry.\n");
    printf("=========================================\n");
}

int main() {
    printf("Ah, Watson! It seems we find ourselves amidst a clerical task.\n");
    display_instructions();
    detective_inquiry();
    printf("The case of the hexadecimal conversion is now closed. Until we meet again!\n");
    return 0;
}