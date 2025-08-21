//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_SIGNATURES 10
#define MAX_PATH_LENGTH 256
#define MAX_SIGNATURE_LENGTH 64

// Structure to hold virus signatures
typedef struct {
    char signature[MAX_SIGNATURE_LENGTH];
} VirusSignature;

// Function to load virus signatures from a file
int load_signatures(const char *filename, VirusSignature *signatures) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signature file");
        return -1;
    }

    int count = 0;
    while (count < MAX_SIGNATURES && fgets(signatures[count].signature, sizeof(signatures[count].signature), file)) {
        strtok(signatures[count].signature, "\n"); // Remove newline character
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if a file is infected based on the virus signatures
int is_infected(const char *filename, VirusSignature *signatures, int sig_count) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file for scanning");
        return -1;
    }

    char buffer[1024];
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < sig_count; i++) {
            if (strstr(buffer, signatures[i].signature)) {
                fclose(file);
                return 1; // File is infected
            }
        }
    }

    fclose(file);
    return 0; // File is clean
}

// Function to scan a directory for files
void scan_directory(const char *directory, VirusSignature *signatures, int sig_count) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (!dp) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dp))) {
        if (entry->d_type == DT_REG) { // Only regular files
            char path[MAX_PATH_LENGTH];
            snprintf(path, sizeof(path), "%s/%s", directory, entry->d_name);
            int result = is_infected(path, signatures, sig_count);

            if (result == 1) {
                printf("Infected file found: %s\n", path);
            } else if (result == -1) {
                printf("Error scanning file: %s\n", path);
            }
        }
    }

    closedir(dp);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <directory_to_scan> <signature_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    VirusSignature signatures[MAX_SIGNATURES];
    int sig_count = load_signatures(argv[2], signatures);
    
    if (sig_count < 1) {
        fprintf(stderr, "No valid virus signatures loaded.\n");
        return EXIT_FAILURE;
    }

    printf("Scanning directory: %s\n", argv[1]);
    scan_directory(argv[1], signatures, sig_count);
    
    return EXIT_SUCCESS;
}