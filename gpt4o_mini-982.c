//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024
#define SCAN_DIRECTORY "./"  // Change this to the directory you want to scan
#define SIGNATURE_FILE "signatures.txt"

bool read_signatures(char signatures[][BUFFER_SIZE], int *count) {
    FILE *file = fopen(SIGNATURE_FILE, "r");
    if (!file) {
        perror("Unable to open signature file");
        return false;
    }
    
    char buffer[BUFFER_SIZE];
    *count = 0;
    
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0;  // Remove newline character
        strcpy(signatures[*count], buffer);
        (*count)++;
    }
    
    fclose(file);
    return true;
}

void scan_file(const char *filename, char signatures[][BUFFER_SIZE], int signature_count) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file for scanning");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;
    
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (int i = 0; i < signature_count; i++) {
            if (strstr(buffer, signatures[i]) != NULL) {
                printf("Warning: Virus found in file %s, signature: %s\n", filename, signatures[i]);
                fclose(file);
                return;
            }
        }
    }
    
    printf("File %s is clean.\n", filename);
    fclose(file);
}

void scan_directory(const char *directory, char signatures[][BUFFER_SIZE], int signature_count) {
    struct dirent *entry;
    DIR *dp = opendir(directory);
    
    if (!dp) {
        perror("Unable to open directory");
        return;
    }
    
    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_type == DT_REG) {  // Check if it's a regular file
            char filepath[BUFFER_SIZE];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            scan_file(filepath, signatures, signature_count);
        } else if (entry->d_type == DT_DIR) {  // Check for subdirectories
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                char subdirectory[BUFFER_SIZE];
                snprintf(subdirectory, sizeof(subdirectory), "%s/%s", directory, entry->d_name);
                scan_directory(subdirectory, signatures, signature_count);
            }
        }
    }
    
    closedir(dp);
}

int main() {
    char signatures[100][BUFFER_SIZE];  // Store up to 100 signatures
    int signature_count = 0;

    // Read signatures from the signature file
    if (!read_signatures(signatures, &signature_count)) {
        return EXIT_FAILURE; // Exit on failure to read signatures
    }

    // Start scanning the specified directory
    printf("Starting virus scan in directory: %s\n", SCAN_DIRECTORY);
    scan_directory(SCAN_DIRECTORY, signatures, signature_count);
    
    printf("Scan completed.\n");
    return EXIT_SUCCESS;  // Indicate success
}