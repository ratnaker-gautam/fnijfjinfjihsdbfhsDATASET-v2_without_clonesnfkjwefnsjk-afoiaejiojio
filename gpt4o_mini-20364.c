//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function to calculate the checksum
unsigned long calculate_checksum(const char *data) {
    unsigned long checksum = 0;
    unsigned long prime = 31; // A prime number for the hash calculation
    size_t length = strlen(data);

    for (size_t i = 0; i < length; i++) {
        checksum += data[i] * (prime ^ (length - i));
    }

    return checksum % 1000000007; // Modulo operation for the checksum
}

// Function to prompt the user for input
void prompt_user_input(char *input_buffer, size_t buffer_size) {
    printf("Please enter a string to calculate its checksum: ");
    if (fgets(input_buffer, buffer_size, stdin)) {
        // Remove newline character from input
        input_buffer[strcspn(input_buffer, "\n")] = 0;
    } else {
        fprintf(stderr, "Failed to read input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the result
void display_result(const char *input_data, unsigned long checksum) {
    printf("Input Data: \"%s\"\n", input_data);
    printf("Calculated Checksum: %lu\n", checksum);
}

// Function to save the checksum in a file
void save_checksum_to_file(const char *filename, const char *input_data, unsigned long checksum) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Input Data: \"%s\", Checksum: %lu\n", input_data, checksum);
    fclose(file);
}

// Main function to execute the checksum calculation program
int main() {
    char input_data[MAX_INPUT_SIZE];
    unsigned long checksum;

    // Getting user input
    prompt_user_input(input_data, sizeof(input_data));

    // Calculating checksum
    checksum = calculate_checksum(input_data);

    // Displaying result
    display_result(input_data, checksum);

    // Saving checksum to file
    save_checksum_to_file("checksum_results.txt", input_data, checksum);

    printf("Checksum result saved to 'checksum_results.txt'.\n");

    return 0;
}