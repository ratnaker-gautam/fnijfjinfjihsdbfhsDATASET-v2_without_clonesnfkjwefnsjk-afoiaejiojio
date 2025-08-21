//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024

// Function to calculate the checksum
unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = 0;
    
    // Iterate through each character in the string and accumulate the sum of ASCII values
    while (*data) {
        checksum += (unsigned int)*data++;
    }
    
    // Return the calculated checksum
    return checksum;
}

// Function to read the content of a file into a buffer
char *read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return NULL;
    }

    char *buffer = (char *)malloc(MAX_BUFFER);
    if (!buffer) {
        perror("Unable to allocate memory");
        fclose(file);
        return NULL;
    }

    size_t bytesRead = fread(buffer, sizeof(char), MAX_BUFFER - 1, file);
    buffer[bytesRead] = '\0'; // Null-terminate the buffer

    fclose(file);
    return buffer;
}

// Function to write the checksum to a file
void write_checksum_to_file(const char *filename, unsigned int checksum) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open output file");
        return;
    }

    fprintf(file, "Checksum: %u\n", checksum);
    fclose(file);
}

// Main artistic function to tie it all together
void display_artistic_title() {
    printf("\n");
    printf("*****************************************\n");
    printf("*      C Checksum Calculator Program    *\n");
    printf("*  by an Artistic Programmer (2023)     *\n");
    printf("*****************************************\n");
    printf("\n");
}

int main(int argc, char *argv[]) {
    // Display a creative title
    display_artistic_title();

    // Check if filename is passed as an argument
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read contents from the file provided
    char *data = read_file(argv[1]);
    if (!data) {
        return EXIT_FAILURE;
    }

    // Calculate the checksum of the data read
    unsigned int checksum = calculate_checksum(data);
    printf("Calculated Checksum: %u\n", checksum);

    // Write the checksum to an output file
    char output_filename[MAX_BUFFER];
    snprintf(output_filename, sizeof(output_filename), "%s.checksum", argv[1]);
    write_checksum_to_file(output_filename, checksum);

    // Cheerful message indicating success
    printf("Checksum successfully written to: %s\n", output_filename);

    // Free the allocated buffer
    free(data);

    // Departure message
    printf("\nThank you for using the C Checksum Calculator!\n");
    printf("**************************\n");
    printf("*     Goodbye!            *\n");
    printf("**************************\n\n");

    return EXIT_SUCCESS;
}