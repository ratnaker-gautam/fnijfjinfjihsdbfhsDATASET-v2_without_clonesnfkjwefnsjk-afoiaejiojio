//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define FILE_HEADER_PATTERN "MYFILEHEADER" // Pattern to identify our files
#define RECOVERY_DIR "recovered_files/"

void create_recovery_dir() {
    // Create a directory to store recovered files if it does not exist
    if (system("mkdir -p " RECOVERY_DIR) == -1) {
        perror("Failed to create recovery directory");
        exit(EXIT_FAILURE);
    }
}

int recover_file(FILE* input_file, long start_pos) {
    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    char recovered_file_name[100];

    // Creating a file name based on starting position, e.g., file_1234.dat
    sprintf(recovered_file_name, RECOVERY_DIR "recovered_%ld.dat", start_pos);
    FILE* output_file = fopen(recovered_file_name, "wb");
    if (output_file == NULL) {
        perror("Error creating output file");
        return -1;
    }

    // Read data from the input file and write to the recovered file
    fseek(input_file, start_pos, SEEK_SET);
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input_file)) > 0) {
        fwrite(buffer, 1, bytes_read, output_file);
        
        // Check if the next part contains the header
        if (bytes_read < BUFFER_SIZE || (strstr(buffer, FILE_HEADER_PATTERN))) {
            break; // Stop if we found another header
        }
    }

    fclose(output_file);
    return 0;
}

void recover_data_from_file(const char* filename) {
    FILE* input_file = fopen(filename, "rb");
    if (input_file == NULL) {
        perror("Error opening input file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    long position = 0;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input_file)) > 0) {
        for (size_t i = 0; i < bytes_read - strlen(FILE_HEADER_PATTERN); i++) {
            // Look for our file header pattern
            if (strncmp(&buffer[i], FILE_HEADER_PATTERN, strlen(FILE_HEADER_PATTERN)) == 0) {
                // If found, it's time to recover the file
                printf("Found file header at position: %ld\n", position + i);
                recover_file(input_file, position + i);
                break; // Stop searching after recovering one file
            }
        }
        position += bytes_read;
        // Reset file position to the current read position for next iterations
        fseek(input_file, position, SEEK_SET);
    }

    fclose(input_file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_to_recover>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    create_recovery_dir();
    recover_data_from_file(argv[1]);

    printf("Recovery completed. Check the 'recovered_files' directory for the recovered files.\n");
    return 0;
}