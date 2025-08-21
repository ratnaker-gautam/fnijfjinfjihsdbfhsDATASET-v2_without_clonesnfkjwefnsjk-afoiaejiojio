//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

// Function to calculate the checksum
unsigned int calculate_checksum(const char *data, size_t length) {
    unsigned int checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += (unsigned char)data[i];
    }
    return checksum;
}

// Function to read the file and calculate its checksum
unsigned int compute_file_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open the file");
        exit(EXIT_FAILURE);
    }

    unsigned char buffer[MAX_BUFFER_SIZE];
    size_t bytesRead;
    unsigned int checksum = 0;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        checksum += calculate_checksum((const char *)buffer, bytesRead);
    }
    
    if (ferror(file)) {
        perror("Error reading the file");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    
    fclose(file);
    return checksum;
}

// Function to display the checksum nicely
void display_checksum(const char *filename, unsigned int checksum) {
    printf("Checksum for file '%s': %u\n", filename, checksum);
}

// Main function to verify correct input and compute checksum
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename1> [filename2 ... filenameN]\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        const char *filename = argv[i];
        unsigned int checksum = compute_file_checksum(filename);
        display_checksum(filename, checksum);
    }

    return EXIT_SUCCESS;
}

// Function that generates a report for multiple files
void generate_report(int argc, char *argv[]) {
    printf("Checksum Report:\n");
    printf("=================\n");

    for (int i = 1; i < argc; i++) {
        const char *filename = argv[i];
        unsigned int checksum = compute_file_checksum(filename);
        printf("File: %s | Checksum: %u\n", filename, checksum);
    }

    printf("=================\n");
}

// Helper function to get user input
void get_user_input(char *buffer, size_t size) {
    printf("Please enter a filename (or type 'exit' to quit): ");
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

// Extended function to handle user input for checksum calculation
void interactive_mode() {
    char filename[MAX_BUFFER_SIZE];
    
    while (1) {
        get_user_input(filename, sizeof(filename));
        if (strcmp(filename, "exit") == 0) {
            printf("Exiting checksum calculator...\n");
            break;
        }
        
        unsigned int checksum = compute_file_checksum(filename);
        display_checksum(filename, checksum);
    }
}

// Function to administer the mode selection
void mode_selection(int argc, char *argv[]) {
    if (argc > 1) {
        generate_report(argc, argv);
    } else {
        interactive_mode();
    }
}

// Optional: a utility function to log messages
void log_message(const char *message) {
    FILE *logfile = fopen("checksum_calculator.log", "a");
    if (logfile) {
        fprintf(logfile, "%s\n", message);
        fclose(logfile);
    }
}