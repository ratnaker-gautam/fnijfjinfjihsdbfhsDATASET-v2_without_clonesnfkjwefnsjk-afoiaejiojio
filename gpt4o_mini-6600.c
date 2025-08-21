//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_SIGNATURES 100
#define MAX_PATH_LENGTH 256
#define MAX_SIG_LENGTH 64

// Function to read virus signatures from a file
int load_signatures(const char *filename, char signatures[MAX_SIGNATURES][MAX_SIG_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open signatures file");
        return -1;
    }

    int i = 0;
    while (fgets(signatures[i], MAX_SIG_LENGTH, file)) {
        signatures[i][strcspn(signatures[i], "\n")] = 0; // Remove newline
        i++;
        if (i >= MAX_SIGNATURES) break; // Limit to maximum signatures
    }

    fclose(file);
    return i; // Return the number of signatures loaded
}

// Function to scan a single file for virus signatures
int scan_file(const char *filepath, char signatures[MAX_SIGNATURES][MAX_SIG_LENGTH], int sig_count) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Could not open file for scanning");
        return -1;
    }

    char buffer[1024];
    int found_virus = 0;

    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < sig_count; i++) {
            if (strstr(buffer, signatures[i]) != NULL) {
                printf("Virus detected in file: %s (Signature: %s)\n", filepath, signatures[i]);
                found_virus = 1;
            }
        }
    }

    fclose(file);
    return found_virus;
}

// Function to scan all files in a directory for viruses
void scan_directory(const char *dir_path, char signatures[MAX_SIGNATURES][MAX_SIG_LENGTH], int sig_count) {
    struct dirent *entry;
    DIR *dp = opendir(dir_path);
    if (!dp) {
        perror("Could not open directory");
        return;
    }

    while ((entry = readdir(dp))) {
        if (entry->d_type == DT_REG) { // Only scan regular files
            char filepath[MAX_PATH_LENGTH];
            snprintf(filepath, sizeof(filepath), "%s/%s", dir_path, entry->d_name);
            scan_file(filepath, signatures, sig_count);
        }
    }

    closedir(dp);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <directory_path> <signatures_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *dir_path = argv[1];
    const char *sig_file = argv[2];
    char signatures[MAX_SIGNATURES][MAX_SIG_LENGTH];
    int sig_count;

    sig_count = load_signatures(sig_file, signatures);
    if (sig_count < 0) {
        return EXIT_FAILURE; // Error loading signatures
    }

    scan_directory(dir_path, signatures, sig_count);

    return EXIT_SUCCESS;
}