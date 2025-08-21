//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH_LENGTH 1024
#define MAX_SIGNATURES 100
#define SIGNATURE_LENGTH 32

// Function to read virus signatures from a file
int load_signatures(const char *filename, char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open signature file");
        return -1;
    }

    int count = 0;
    while (count < MAX_SIGNATURES && fgets(signatures[count], SIGNATURE_LENGTH, file)) {
        signatures[count][strcspn(signatures[count], "\n")] = 0; // Remove newline
        count++;
    }
    fclose(file);
    return count;
}

// Function to check if the file contains any virus signatures
int scan_file(const char *filepath, char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH], int sig_count) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Could not open file for scanning");
        return 0;  // Consider file unreadable as no virus detected
    }

    char buffer[256];
    while (fread(buffer, 1, sizeof(buffer), file) == sizeof(buffer)) {
        for (int i = 0; i < sig_count; i++) {
            if (strstr(buffer, signatures[i])) {
                fclose(file);
                return 1;  // Virus detected
            }
        }
    }
    fclose(file);
    return 0;  // No virus detected
}

// Function to recursively scan directories
void scan_directory(const char *dirpath, char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH], int sig_count) {
    DIR *dir = opendir(dirpath);
    struct dirent *entry;

    if (!dir) {
        perror("Could not open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char fullpath[MAX_PATH_LENGTH];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);

            if (entry->d_type == DT_DIR) {
                // Recursively scan subdirectory
                scan_directory(fullpath, signatures, sig_count);
            } else if (entry->d_type == DT_REG) {
                // Scan regular file for viruses
                printf("Scanning file: %s...\n", fullpath);
                if (scan_file(fullpath, signatures, sig_count)) {
                    printf("Virus detected in: %s\n", fullpath);
                }
            }
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <signature_file> <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH];
    int sig_count = load_signatures(argv[1], signatures);
    if (sig_count < 0) {
        return EXIT_FAILURE;
    }

    printf("Loaded %d signatures. Starting scan...\n", sig_count);
    scan_directory(argv[2], signatures, sig_count);
    printf("Scan completed.\n");

    return EXIT_SUCCESS;
}