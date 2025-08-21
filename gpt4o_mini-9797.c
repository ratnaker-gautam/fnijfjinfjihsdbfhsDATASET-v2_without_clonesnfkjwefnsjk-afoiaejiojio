//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char data[MAX_SIZE];
    size_t length;
} InputData;

unsigned long calculate_checksum(const char *data, size_t length) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
    }
    return checksum;
}

void prompt_for_input(InputData *input) {
    printf("Enter data for checksum calculation (max %d characters):\n", MAX_SIZE - 1);
    if (fgets(input->data, MAX_SIZE, stdin) == NULL) {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }
    // Remove newline character if present
    size_t len = strlen(input->data);
    if (len > 0 && input->data[len - 1] == '\n') {
        input->data[len - 1] = '\0';
    }
    input->length = strlen(input->data);
}

void display_checksum(const unsigned long checksum) {
    printf("Calculated checksum: %lu\n", checksum);
}

int main() {
    InputData input;
    unsigned long checksum;

    // Get user input
    prompt_for_input(&input);

    // Calculate the checksum
    checksum = calculate_checksum(input.data, input.length);

    // Display the checksum
    display_checksum(checksum);

    // Ask for another round of input
    char choice;
    while (1) {
        printf("Would you like to enter another string for checksum calculation? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear input buffer
        
        if (choice == 'y' || choice == 'Y') {
            prompt_for_input(&input);
            checksum = calculate_checksum(input.data, input.length);
            display_checksum(checksum);
        } else if (choice == 'n' || choice == 'N') {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }
    }
    
    return 0;
}