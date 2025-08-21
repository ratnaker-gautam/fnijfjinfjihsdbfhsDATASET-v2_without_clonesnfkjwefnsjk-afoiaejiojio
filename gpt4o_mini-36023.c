//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum of a given string
unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = 0;
    while (*data) {
        checksum += (unsigned char)(*data);
        data++;
    }
    return checksum;
}

// Function to read a file and calculate its checksum
unsigned int file_checksum(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("File opening failed");
        return 0;
    }

    unsigned int checksum = 0;
    unsigned char buffer[1024];
    
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (size_t i = 0; i < sizeof(buffer); i++) {
            checksum += buffer[i];
        }
    }
    
    fclose(file);
    return checksum;
}

// Function to display the usage of the program
void display_usage(const char *progname) {
    printf("Usage: %s <filename>\n", progname);
    printf("Calculate and display the checksum of a file.\n");
}

// Function to remove newline characters from a string
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: No filename provided.\n");
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char *filename = argv[1];
    
    // Calculate checksum for the provided file
    unsigned int checksum = file_checksum(filename);
    
    if (checksum == 0) {
        printf("Error: Could not calculate checksum for file %s.\n", filename);
        return EXIT_FAILURE;
    }

    printf("Checksum for file %s : %u\n", filename, checksum);

    // Additional functionality: checksum of user input
    char user_input[256];
    printf("Enter a string to calculate its checksum: ");
    fgets(user_input, sizeof(user_input), stdin);
    trim_newline(user_input);
    
    unsigned int input_checksum = calculate_checksum(user_input);
    printf("Checksum for input string: %u\n", input_checksum);
    
    return EXIT_SUCCESS;
}