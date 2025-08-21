//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LENGTH 512
#define SIGNATURE_FILE "signatures.txt"
#define BUFFER_SIZE 4096

// Function to load known virus signatures
int load_signatures(char **signatures) {
    FILE *file = fopen(SIGNATURE_FILE, "r");
    if (file == NULL) {
        perror("Could not open signature file");
        return -1;
    }
    
    size_t count = 0;
    char buffer[BUFFER_SIZE];
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character

        signatures[count] = malloc(strlen(buffer) + 1);
        if (signatures[count] == NULL) {
            perror("Memory allocation failed");
            fclose(file);
            return -1;
        }

        strcpy(signatures[count], buffer);
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to check if a file contains a virus signature
int check_file(const char *file_path, char **signatures, int signature_count) {
    FILE *file = fopen(file_path, "rb");
    if (file == NULL) {
        perror("Could not open file for scanning");
        return 0;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < signature_count; i++) {
            if (strstr(buffer, signatures[i]) != NULL) {
                fclose(file);
                return 1; // Virus found
            }
        }
    }

    fclose(file);
    return 0; // No virus found
}

// Function to scan a directory recursively
void scan_directory(const char *dir_path, char **signatures, int signature_count) {
    struct dirent *entry;
    DIR *dir = opendir(dir_path);

    if (dir == NULL) {
        perror("Could not open directory");
        return;
    }

    char full_path[MAX_PATH_LENGTH];

    while ((entry = readdir(dir)) != NULL) {
        // Skip '.' and '..' entries
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
        struct stat statbuf;

        if (stat(full_path, &statbuf) == -1) {
            perror("Could not stat file");
            continue;
        }

        if (S_ISDIR(statbuf.st_mode)) {
            // Recursively scan the directory
            scan_directory(full_path, signatures, signature_count);
        } else {
            // Check the file for viruses
            if (check_file(full_path, signatures, signature_count)) {
                printf("Virus detected in: %s\n", full_path);
            }
        }
    }

    closedir(dir);
}

int main() {
    char *signatures[100];
    int signature_count;

    // Load virus signatures
    signature_count = load_signatures(signatures);
    if (signature_count < 0) {
        return EXIT_FAILURE; // Exit if there was an error loading signatures
    }

    // Get the directory to scan from the user
    char dir_to_scan[MAX_PATH_LENGTH];
    printf("Enter directory to scan: ");
    fgets(dir_to_scan, sizeof(dir_to_scan), stdin);
    dir_to_scan[strcspn(dir_to_scan, "\n")] = 0; // Remove newline character

    // Scan the directory
    scan_directory(dir_to_scan, signatures, signature_count);

    // Free allocated memory for signatures
    for (int i = 0; i < signature_count; i++) {
        free(signatures[i]);
    }

    return EXIT_SUCCESS;
}