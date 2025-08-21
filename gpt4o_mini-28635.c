//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum
unsigned int calculate_checksum(const char *input_string) {
    unsigned int checksum = 0; 
    for (int i = 0; i < strlen(input_string); i++) {
        checksum += (unsigned char)input_string[i]; 
    }
    return checksum; 
}

// Function to display the checksum
void display_checksum(unsigned int checksum) {
    printf("The calculated checksum is: %u\n", checksum);
}

// Function to capture user input
void get_user_input(char *input_string, size_t size) {
    printf("Enter a string to calculate its checksum: ");
    fgets(input_string, size, stdin);
    
    // Removing the newline character if present
    input_string[strcspn(input_string, "\n")] = 0;
}

// Function to present instructions
void show_instructions() {
    printf("Welcome to the Checksum Calculator!\n");
    printf("This program will calculate the checksum of the string you enter.\n");
    printf("Simply input your string when prompted, and let the magic unfold!\n");
}

// Main function - the starting point of our program
int main() {
    // Displaying welcome message and instructions
    show_instructions();

    // Buffer to store user input
    char input_string[256];
    
    // Get user input
    get_user_input(input_string, sizeof(input_string));
    
    // Calculating the checksum
    unsigned int checksum = calculate_checksum(input_string);

    // Displaying the checksum to the user
    display_checksum(checksum);
    
    // Let's add a feature to re-calculate if desired!
    char choice;
    while(1) {
        printf("Do you want to calculate another checksum? (y/n): ");
        choice = getchar(); getchar(); // to capture the newline after the choice

        if (choice == 'y' || choice == 'Y') {
            get_user_input(input_string, sizeof(input_string));
            checksum = calculate_checksum(input_string);
            display_checksum(checksum);
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for using the Checksum Calculator! Goodbye!\n");
            break;
        } else {
            printf("Invalid choice! Please enter 'y' to continue or 'n' to exit.\n");
        }
    }

    return 0; // Return success
}