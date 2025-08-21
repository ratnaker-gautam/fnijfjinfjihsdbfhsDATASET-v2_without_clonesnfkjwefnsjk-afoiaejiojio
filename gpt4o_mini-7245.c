//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_SIG_SIZE 256
#define MAX_FILES 1024

// Structure to hold virus signature
typedef struct {
    char signature[MAX_SIG_SIZE];
} VirusSignature;

// Function to load virus signatures from a file
int load_signatures(const char *filename, VirusSignature *signatures) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signature file");
        return -1;
    }

    int count = 0;
    while (fgets(signatures[count].signature, MAX_SIG_SIZE, file)) {
        // Remove newline character if present
        signatures[count].signature[strcspn(signatures[count].signature, "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Function to scan a single file for virus signatures
int scan_file(const char *filepath, VirusSignature *signatures, int sig_count) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    char buffer[1024];
    size_t bytesRead;
    int found = 0;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < sig_count; ++i) {
            if (strstr(buffer, signatures[i].signature) != NULL) {
                printf("Virus detected in file: %s, signature: %s\n", filepath, signatures[i].signature);
                found = 1;
                break; // Stop checking after the first match
            }
        }
    }

    fclose(file);
    return found;
}

// Function to scan all files in a directory
void scan_directory(const char *directory, VirusSignature *signatures, int sig_count) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (!dp) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_type == DT_REG) {  // Regular file
            char filepath[1024];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            scan_file(filepath, signatures, sig_count);
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <directory> <signature_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *directory = argv[1];
    const char *signature_file = argv[2];
    
    VirusSignature signatures[MAX_FILES];
    int signature_count = load_signatures(signature_file, signatures);
    
    if (signature_count < 0) {
        return EXIT_FAILURE; // Error loading signatures
    }

    printf("Scanning directory: %s\n", directory);
    scan_directory(directory, signatures, signature_count);

    printf("Scan complete.\n");

    return EXIT_SUCCESS;
}