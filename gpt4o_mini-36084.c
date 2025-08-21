//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Structure to hold metadata information
typedef struct {
    char filename[256];
    size_t size;
    char creation_date[20];
    char last_modified_date[20];
    char file_type[20];
} Metadata;

// Function to set file metadata
void set_metadata(Metadata *data, const char *filename) {
    // Set the filename
    strncpy(data->filename, filename, sizeof(data->filename) - 1);
    data->filename[sizeof(data->filename) - 1] = '\0';

    // Simulate file size and types
    data->size = rand() % 10000; // Random size up to 10,000 bytes
    strncpy(data->file_type, "text/plain", sizeof(data->file_type) - 1);
    data->file_type[sizeof(data->file_type) - 1] = '\0';

    // Dummy date values
    strncpy(data->creation_date, "2023-10-01", sizeof(data->creation_date) - 1);
    data->creation_date[sizeof(data->creation_date) - 1] = '\0';
    strncpy(data->last_modified_date, "2023-10-10", sizeof(data->last_modified_date) - 1);
    data->last_modified_date[sizeof(data->last_modified_date) - 1] = '\0';
}

// Function to display metadata
void display_metadata(Metadata *data) {
    printf("File Metadata:\n");
    printf("Filename: %s\n", data->filename);
    printf("Size: %zu bytes\n", data->size);
    printf("Creation Date: %s\n", data->creation_date);
    printf("Last Modified Date: %s\n", data->last_modified_date);
    printf("File Type: %s\n", data->file_type);
}

// Function to write metadata to a file
void write_metadata_to_file(Metadata *data, const char *output_file) {
    FILE *file = fopen(output_file, "a");
    if (!file) {
        fprintf(stderr, "Error opening file for writing: %s\n", strerror(errno));
        return;
    }
    fprintf(file, "Filename: %s\nSize: %zu bytes\nCreation Date: %s\nLast Modified Date: %s\nFile Type: %s\n\n",
            data->filename, data->size, data->creation_date, data->last_modified_date, data->file_type);
    fclose(file);
}

// Function to read metadata from a file and print it
void read_metadata_from_file(const char *input_file) {
    FILE *file = fopen(input_file, "r");
    if (!file) {
        fprintf(stderr, "Error opening file for reading: %s\n", strerror(errno));
        return;
    }

    char line[512];
    printf("Reading Metadata from %s:\n", input_file);
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

// Main function
int main() {
    srand((unsigned int) time(NULL)); // Seed random number generator

    Metadata meta_data;
    char input_file[256];
    char output_file[256];

    // Get user input for the filename and output file
    printf("Enter the filename to extract metadata: ");
    scanf("%255s", input_file);
    printf("Enter the output file to store metadata: ");
    scanf("%255s", output_file);

    // Set and display metadata
    set_metadata(&meta_data, input_file);
    display_metadata(&meta_data);

    // Write metadata to output file
    write_metadata_to_file(&meta_data, output_file);
    
    // Read and display the written metadata from a file
    read_metadata_from_file(output_file);
    
    return 0;
}