//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024
#define MAX_SIGNATURES 100
#define SIGNATURE_LENGTH 64

// Function to read virus signatures from a file
int load_signatures(const char *filename, char signatures[][SIGNATURE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signature file");
        return -1;
    }

    int count = 0;
    while (fgets(signatures[count], SIGNATURE_LENGTH, file) != NULL && count < MAX_SIGNATURES) {
        signatures[count][strcspn(signatures[count], "\n")] = 0; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to scan a file for virus signatures
int scan_file(const char *filepath, char signatures[][SIGNATURE_LENGTH], int signature_count) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Failed to open file for scanning");
        return 0; // Treat as no infection
    }

    unsigned char buffer[1024];
    size_t bytesRead;
    int found = 0;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < signature_count; i++) {
            if (strstr((char*)buffer, signatures[i]) != NULL) {
                found++;
                printf("Virus found in file: %s -> Signature: %s\n", filepath, signatures[i]);
            }
        }
    }

    fclose(file);
    return found;
}

// Function to recursively scan directories
void scan_directory(const char *directory, char signatures[][SIGNATURE_LENGTH], int signature_count) {
    struct dirent *entry;
    struct stat statbuf;
    DIR *dir = opendir(directory);

    if (dir == NULL) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        char path[MAX_PATH];
        snprintf(path, sizeof(path), "%s/%s", directory, entry->d_name);

        // Skip the "." and ".." entries
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            if (stat(path, &statbuf) == -1) {
                perror("Failed to get file status");
                continue;
            }

            if (S_ISDIR(statbuf.st_mode)) {
                // If it is a directory, recurse into it
                scan_directory(path, signatures, signature_count);
            } else {
                // If it's a file, scan it
                scan_file(path, signatures, signature_count);
            }
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <signature_file> <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH];
    int signature_count = load_signatures(argv[1], signatures);

    if (signature_count < 0) {
        return EXIT_FAILURE;
    }

    scan_directory(argv[2], signatures, signature_count);

    printf("Scanning completed.\n");
    return EXIT_SUCCESS;
}