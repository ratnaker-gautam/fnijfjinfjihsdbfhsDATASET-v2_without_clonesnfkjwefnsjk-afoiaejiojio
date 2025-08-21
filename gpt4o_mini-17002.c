//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256

// Function to calculate checksum
int calculate_checksum(const char *str) {
    int checksum = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        checksum += (unsigned char)str[i];
    }
    return checksum % 256; // Limit checksum to 0-255
}

// Function to get user input safely
void get_user_input(char *buffer, size_t size) {
    printf("Please enter a string (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline character if present
        size_t length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        }
    }
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    int checksum;

    // Welcome message
    printf("Welcome to the Checksum Calculator!\n");
    
    // Get user input
    get_user_input(user_input, sizeof(user_input));

    // Calculate checksum
    checksum = calculate_checksum(user_input);
    
    // Print the result
    printf("You entered: \"%s\"\n", user_input);
    printf("Calculated checksum: %d\n", checksum);

    // Extra: checksum in hexadecimal
    printf("Checksum (Hex): 0x%X\n", checksum);
    
    // A fun loop to allow additional checksums
    char choice;
    do {
        get_user_input(user_input, sizeof(user_input));
        checksum = calculate_checksum(user_input);

        printf("You entered: \"%s\"\n", user_input);
        printf("Calculated checksum: %d\n", checksum);
        printf("Checksum (Hex): 0x%X\n", checksum);

        printf("Do you want to calculate another checksum? (y/n): ");
        choice = getchar();
        getchar(); // To consume the newline character left in the buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Checksum Calculator. Goodbye!\n");
    return 0;
}