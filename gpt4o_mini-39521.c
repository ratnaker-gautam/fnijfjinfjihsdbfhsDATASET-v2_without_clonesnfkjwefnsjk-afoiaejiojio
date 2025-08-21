//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum of a string
unsigned long calculate_checksum(const char *str) {
    unsigned long checksum = 0;

    while (*str) {
        checksum += (unsigned char)(*str); // Adding ASCII value of each character
        str++;
    }

    return checksum;
}

int main() {
    char input[256];
    unsigned long checksum;

    printf("Welcome to the Relaxed Checksum Calculator!\n");
    printf("Enter a string to compute its checksum (max 255 characters): \n");

    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character that fgets may add
        input[strcspn(input, "\n")] = 0;
        
        // Calculate checksum
        checksum = calculate_checksum(input);
        
        // Print the results
        printf("You entered: \"%s\"\n", input);
        printf("The checksum of the string is: %lu\n", checksum);
    } else {
        printf("Oops! Something went wrong while reading your input.\n");
    }

    // Let's have some fun with additional interactions!
    char choice[10];
    printf("\nWould you like to calculate another checksum? (yes/no): ");
    fgets(choice, sizeof(choice), stdin);
    choice[strcspn(choice, "\n")] = 0; // Remove newline

    while (strcasecmp(choice, "yes") == 0) {
        printf("Enter another string: ");
        if (fgets(input, sizeof(input), stdin) != NULL) {
            input[strcspn(input, "\n")] = 0;
            checksum = calculate_checksum(input);
            printf("You entered: \"%s\"\n", input);
            printf("The checksum of the string is: %lu\n", checksum);
        }
        printf("\nWould you like to calculate another checksum? (yes/no): ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove newline
    }

    printf("Thank you for using the Relaxed Checksum Calculator! Have a great day!\n");
    return 0;
}