//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: introspective
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate checksum
uint32_t calculate_checksum(const char *data) {
    uint32_t checksum = 0;
    while (*data) {
        checksum += *data++;
    }
    return checksum;
}

// Function to read file and calculate checksum
uint32_t checksum_from_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    uint32_t checksum = 0;
    char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytes_read; ++i) {
            checksum += buffer[i];
        }
    }

    fclose(file);
    return checksum;
}

// Function to simulate user input and checksum generation
void user_input_checksum() {
    char input[1024];
    printf("Enter data to calculate checksum:\n");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
        uint32_t checksum = calculate_checksum(input);
        printf("Checksum: %u\n", checksum);
    } else {
        fprintf(stderr, "Error reading input.\n");
    }
}

// Main program loop
void main_loop() {
    char choice[10];

    while (1) {
        printf("Checksum Calculator\n");
        printf("1. Calculate checksum from input string\n");
        printf("2. Calculate checksum from file\n");
        printf("3. Exit\n");
        printf("Choose an option: ");

        if (fgets(choice, sizeof(choice), stdin) != NULL) {
            switch (atoi(choice)) {
                case 1:
                    user_input_checksum();
                    break;
                case 2: {
                    char filename[256];
                    printf("Enter the filename to calculate checksum: ");
                    if (fgets(filename, sizeof(filename), stdin) != NULL) {
                        filename[strcspn(filename, "\n")] = 0; // Remove trailing newline
                        uint32_t checksum = checksum_from_file(filename);
                        printf("Checksum of file %s: %u\n", filename, checksum);
                    }
                    break;
                }
                case 3:
                    printf("Exiting program. Thank you!\n");
                    exit(EXIT_SUCCESS);
                default:
                    printf("Invalid option. Please try again.\n");
            }
        } else {
            fprintf(stderr, "Error reading choice.\n");
        }
    }
}

// Entry point of the program
int main(void) {
    main_loop();
    return 0;
}