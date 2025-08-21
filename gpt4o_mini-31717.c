//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = 0;
    
    while (*data) {
        checksum += *data++;
    }
    
    return checksum;
}

void display_checksum(const char *data, unsigned int checksum) {
    printf("Data: \"%s\"\n", data);
    printf("Checksum: %u\n", checksum);
}

void read_input(char *buffer, size_t size) {
    printf("Enter a string to calculate its checksum (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0;  // Remove newline character
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }
}

void save_to_file(const char *filename, const char *data, unsigned int checksum) {
    FILE *file = fopen(filename, "a");
    
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "Data: \"%s\", Checksum: %u\n", data, checksum);
    fclose(file);
}

void read_from_file(const char *filename) {
    char line[BUFFER_SIZE];
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        fprintf(stderr, "Error opening file for reading: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    printf("Contents of %s:\n", filename);
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }
    
    fclose(file);
}

int main() {
    char input[BUFFER_SIZE];
    unsigned int checksum;
    const char *filename = "checksums.log";

    printf("Welcome to the Checksum Calculator!\n");
    
    // Reading user input
    read_input(input, sizeof(input));

    // Calculating checksum
    checksum = calculate_checksum(input);

    // Displaying the results
    display_checksum(input, checksum);

    // Saving results to file
    save_to_file(filename, input, checksum);
    
    // Optionally read previous entries from the log file
    printf("\nDo you want to see previous checksum entries? (y/n): ");
    char choice;
    choice = getchar();
    
    if (choice == 'y' || choice == 'Y') {
        read_from_file(filename);
    } else {
        printf("Thank you for using the Checksum Calculator! Exiting...\n");
    }

    return 0;
}