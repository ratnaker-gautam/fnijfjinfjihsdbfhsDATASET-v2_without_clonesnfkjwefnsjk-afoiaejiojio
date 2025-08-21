//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_SIGNATURES 10
#define MAX_PATH_LENGTH 256
#define MAX_SIGNATURE_LENGTH 64
#define BUFFER_SIZE 1024

// Function to load malware signatures
int load_signatures(const char *filename, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signature file");
        return -1;
    }

    int count = 0;
    while (count < MAX_SIGNATURES && fgets(signatures[count], MAX_SIGNATURE_LENGTH, file)) {
        // Remove newline character from the signature
        signatures[count][strcspn(signatures[count], "\n")] = '\0';
        count++;
    }

    fclose(file);
    return count;
}

// Function to scan a file for any known signatures
int scan_file(const char *filepath, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH], int signature_count) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Failed to open file for scanning");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    int found = 0;

    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        for (int i = 0; i < signature_count; i++) {
            if (strstr(buffer, signatures[i]) != NULL) {
                printf("Malware signature '%s' found in file: %s\n", signatures[i], filepath);
                found = 1;
            }
        }
    }

    fclose(file);
    return found;
}

// Function to scan a directory for files
void scan_directory(const char *directory, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH], int signature_count) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (dp == NULL) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_type == DT_REG) { // Check if it is a regular file
            char filepath[MAX_PATH_LENGTH];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            if (scan_file(filepath, signatures, signature_count)) {
                // If signatures found, we might also log it
                // In a more extensive program, we could keep track of all findings
            }
        } else if (entry->d_type == DT_DIR && strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char subdir[MAX_PATH_LENGTH];
            snprintf(subdir, sizeof(subdir), "%s/%s", directory, entry->d_name);
            scan_directory(subdir, signatures, signature_count); // Recursively scan subdirectories
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <signature_file.txt> <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH];
    int signature_count = load_signatures(argv[1], signatures);
    if (signature_count < 0) {
        return EXIT_FAILURE;
    }

    scan_directory(argv[2], signatures, signature_count);
    return EXIT_SUCCESS;
}