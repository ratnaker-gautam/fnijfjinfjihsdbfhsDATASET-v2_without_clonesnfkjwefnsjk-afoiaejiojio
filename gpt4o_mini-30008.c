//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024
#define MAX_SIGNATURES 100
#define SIGNATURE_LENGTH 16

// Structure to hold virus signatures
typedef struct {
    char name[50];         // Virus name
    char signature[SIGNATURE_LENGTH]; // Virus binary signature
} VirusSignature;

// Function to load virus signatures from a file
int loadSignatures(VirusSignature *signatures, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open signature file");
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%49s %15s", signatures[count].name, signatures[count].signature) == 2) {
        count++;
        if (count >= MAX_SIGNATURES) {
            break;
        }
    }
    fclose(file);
    return count;
}

// Function to scan a single file for a virus signature
int scanFile(const char *filePath, VirusSignature *signatures, int sigCount) {
    FILE *file = fopen(filePath, "rb");
    if (!file) {
        perror("Could not open file to scan");
        return 0;
    }

    unsigned char buffer[SIGNATURE_LENGTH];
    size_t bytesRead;
    int found = 0;

    while ((bytesRead = fread(buffer, 1, SIGNATURE_LENGTH, file)) == SIGNATURE_LENGTH) {
        for (int i = 0; i < sigCount; i++) {
            if (memcmp(buffer, signatures[i].signature, SIGNATURE_LENGTH) == 0) {
                printf("Virus found: %s in file: %s\n", signatures[i].name, filePath);
                found = 1;
            }
        }
        fseek(file, 1, SEEK_SET); // Move forward one byte for the next scan
    }

    fclose(file);
    return found;
}

// Function to recursively scan a directory
void scanDirectory(const char *directory, VirusSignature *signatures, int sigCount) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (!dp) {
        perror("Could not open directory");
        return;
    }

    while ((entry = readdir(dp))) {
        // Skip current and parent directories
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char fullPath[MAX_PATH];
        snprintf(fullPath, MAX_PATH, "%s/%s", directory, entry->d_name);

        struct stat fileStat;
        if (stat(fullPath, &fileStat) == -1) {
            perror("Could not retrieve file status");
            continue;
        }

        // If it's a directory, scan it recursively
        if (S_ISDIR(fileStat.st_mode)) {
            scanDirectory(fullPath, signatures, sigCount);
        } else {
            // If it's a file, scan it for viruses
            scanFile(fullPath, signatures, sigCount);
        }
    }
    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <signature file> <path to scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    VirusSignature signatures[MAX_SIGNATURES];
    int sigCount = loadSignatures(signatures, argv[1]);
    if (sigCount < 0) {
        return EXIT_FAILURE;
    }

    printf("Loaded %d virus signatures from %s.\n", sigCount, argv[1]);
    printf("Scanning directory: %s\n", argv[2]);

    scanDirectory(argv[2], signatures, sigCount);

    return EXIT_SUCCESS;
}