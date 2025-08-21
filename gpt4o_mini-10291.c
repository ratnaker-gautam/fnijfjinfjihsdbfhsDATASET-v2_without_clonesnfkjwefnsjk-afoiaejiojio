//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256
#define CHECKSUM_BASE 31

// A function to calculate checksum of the input string
unsigned long calculate_checksum(const char *input) {
    unsigned long checksum = 0;
    const char *ptr = input;

    // Characters contribute "magic" values to the checksum
    while (*ptr) {
        checksum = (checksum * CHECKSUM_BASE) + (unsigned long)(*ptr);
        ptr++;
    }

    return checksum;
}

// A function to display the enchanting message
void display_enchanting_message(const char *input, unsigned long checksum) {
    printf("You have ventured into the realm of strings...\n");
    printf("Behold! The input you've provided glows with celestial magic:\n");
    printf("     '%s'\n", input);
    printf("From the ether, a powerful checksum is conjured...\n");
    printf("The mystical checksum value is: %lu\n", checksum);
    printf("May this value safeguard your data on its journeys!\n");
}

// The main function to embark on a checksum adventure
int main() {
    char input[MAX_INPUT_LENGTH];

    printf("Welcome, brave traveler! Enter a string to unveil its magic:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Strip newline character if present
        input[strcspn(input, "\n")] = 0;

        // Calculate the magical checksum
        unsigned long checksum = calculate_checksum(input);

        // Display the enchanting message
        display_enchanting_message(input, checksum);
    } else {
        printf("Alas! The incantation was not successful. Please try again.\n");
    }

    // Exit the adventure
    printf("Thank you for participating! Safe travels, brave soul!\n");
    return 0;
}