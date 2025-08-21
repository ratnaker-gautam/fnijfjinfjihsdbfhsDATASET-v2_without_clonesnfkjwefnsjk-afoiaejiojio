//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define FILE_NAME_MAX 256

typedef struct {
    char filename[FILE_NAME_MAX];
    uint32_t checksum;
} FileChecksum;

uint32_t calculate_checksum(const char *filename) {
    FILE *file;
    uint32_t checksum = 0;
    int ch;

    if ((file = fopen(filename, "rb")) == NULL) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        return 0;
    }

    while ((ch = fgetc(file)) != EOF) {
        checksum += (uint32_t)ch; // Simple checksum logic
    }
   
    fclose(file);
    return checksum;
}

void process_files(FileChecksum *fileChecksums, size_t count) {
    printf("%-30s %s\n", "File Name", "Checksum");
    printf("-----------------------------------------------\n");
    for (size_t i = 0; i < count; ++i) {
        printf("%-30s %u\n", fileChecksums[i].filename, fileChecksums[i].checksum);
    }
}

void get_file_names(FileChecksum *fileChecksums, size_t *count) {
    char command[BUFFER_SIZE];
    FILE *fp;

    printf("Enter the path to the directory containing files: ");
    fgets(command, sizeof(command), stdin);
    
    // Remove newline character from input
    command[strcspn(command, "\n")] = 0;
    
    snprintf(command, sizeof(command), "ls %s", command);
    if ((fp = popen(command, "r")) == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(fileChecksums[*count].filename, sizeof(fileChecksums[*count].filename), fp) != NULL) {
        // Remove newline character from filename
        fileChecksums[*count].filename[strcspn(fileChecksums[*count].filename, "\n")] = 0;
        
        // Calculate checksum for the file and store it
        fileChecksums[*count].checksum = calculate_checksum(fileChecksums[*count].filename);
        
        (*count)++;
    }

    pclose(fp);
}

int main(void) {
    FileChecksum fileChecksums[BUFFER_SIZE];
    size_t count = 0;
    char option;

    printf("Welcome to the C Checksum Calculator!\n");
    
    while (1) {
        printf("Please choose an option:\n");
        printf("1. Calculate checksums of files in a directory\n");
        printf("2. Quit\n");
        printf("Your choice: ");
        
        option = getchar();
        getchar(); // Clear newline character from input buffer

        if (option == '1') {
            get_file_names(fileChecksums, &count);
            process_files(fileChecksums, count);
            count = 0; // Reset count for next operation
        } else if (option == '2') {
            printf("Exiting the program.\n");
            break;
        } else {
            printf("Invalid option! Please choose again.\n");
        }
    }

    return 0;
}