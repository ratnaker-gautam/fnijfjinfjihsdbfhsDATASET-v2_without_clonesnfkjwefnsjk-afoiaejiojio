//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Function to calculate checksum
unsigned int calculate_checksum(const char *str) {
    unsigned int checksum = 0;
    while (*str) {
        checksum += (unsigned char)(*str);
        str++;
    }
    return checksum;
}

// Function to get user input
void get_input(char *buffer, size_t size) {
    printf("🎉 Please enter the string for which you want to calculate the checksum: ");
    // Using fgets for safety to avoid buffer overflow
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

// Function to display the result
void display_result(const char *input_string, unsigned int checksum) {
    printf("🎊 Input String: \"%s\"\n", input_string);
    printf("✨ Calculated Checksum: %u\n", checksum);
    if (checksum % 2 == 0) {
        printf("🎈 Hooray! The checksum is an even number!\n");
    } else {
        printf("🎉 Yay! The checksum is an odd number!\n");
    }
}

int main() {
    // Cheerful message!
    printf("🌟 Welcome to the Checksum Calculator! 🌟\n");
    
    char input_string[256];
    
    // Get input from the user
    get_input(input_string, sizeof(input_string));
    
    // Calculate checksum
    unsigned int checksum = calculate_checksum(input_string);
    
    // Display the result
    display_result(input_string, checksum);
    
    // Fun ending message
    printf("🎈 Thank you for using the Checksum Calculator! Have a wonderful day! 🎈\n");
    
    return 0;
}