//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LENGTH 1024
#define SIGNATURE_FILE "signature.txt"

// Function to read virus signatures from a file
void load_signatures(char signatures[][128], int *count) {
    FILE *file = fopen(SIGNATURE_FILE, "r");
    if (!file) {
        perror("Could not open signature file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (fgets(signatures[*count], sizeof(signatures[0]), file)) {
        // Remove newline character
        signatures[*count][strcspn(signatures[*count], "\n")] = 0;
        (*count)++;
    }
    fclose(file);
}

// Function to scan a file for virus signatures
int scan_file(const char *file_path, char signatures[][128], int signature_count) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        perror("Could not open file");
        return 0; // Error opening file
    }

    char buffer[1024];
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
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

// Function to recursively scan a directory
void scan_directory(const char *dir_path, char signatures[][128], int signature_count) {
    DIR *d;
    struct dirent *dir;
    struct stat file_stat;

    d = opendir(dir_path);
    if (!d) {
        perror("Could not open directory");
        return;
    }

    while ((dir = readdir(d)) != NULL) {
        if (strcmp(dir->d_name, ".") != 0 && strcmp(dir->d_name, "..") != 0) {
            char current_path[MAX_PATH_LENGTH];
            snprintf(current_path, sizeof(current_path), "%s/%s", dir_path, dir->d_name);
            
            if (stat(current_path, &file_stat) == 0) {
                if (S_ISDIR(file_stat.st_mode)) {
                    // Recursively scan subdirectory
                    scan_directory(current_path, signatures, signature_count);
                } else if (S_ISREG(file_stat.st_mode)) {
                    // Scan file
                    if (scan_file(current_path, signatures, signature_count)) {
                        printf("Virus found in: %s\n", current_path);
                    }
                }
            }
        }
    }

    closedir(d);
}

// Main function to initialize the scanner
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char signatures[100][128];
    int signature_count = 0;

    // Load signatures
    load_signatures(signatures, &signature_count);

    // Scan the specified directory
    printf("Scanning directory: %s\n", argv[1]);
    scan_directory(argv[1], signatures, signature_count);
    printf("Scanning completed.\n");

    return EXIT_SUCCESS;
}