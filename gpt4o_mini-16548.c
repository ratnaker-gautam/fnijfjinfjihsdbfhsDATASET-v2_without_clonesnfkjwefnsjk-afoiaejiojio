//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024
#define MAX_SIGNATURE 256
#define SIGNATURE_FILE "viruses.txt"

// Structure to hold antivirus signatures
typedef struct {
    char name[MAX_SIGNATURE]; // Name of the virus
    char signature[MAX_SIGNATURE]; // Signature of the virus
} VirusSignature;

// Function to load virus signatures from a file
int loadSignatures(VirusSignature **signatures) {
    FILE *file = fopen(SIGNATURE_FILE, "r");
    if (!file) {
        fprintf(stderr, "Failed to open signatures file %s\n", SIGNATURE_FILE);
        return -1;
    }

    *signatures = malloc(MAX_SIGNATURE * sizeof(VirusSignature));
    if (*signatures == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%s %s", (*signatures)[count].name, (*signatures)[count].signature) == 2) {
        count++;
    }

    fclose(file);
    return count; // Return the number of signatures loaded
}

// Function to search for virus signatures in a file
int scanFile(const char *filePath, VirusSignature *signatures, int signatureCount) {
    FILE *file = fopen(filePath, "rb");
    if (!file) {
        fprintf(stderr, "Failed to open file %s\n", filePath);
        return -1;
    }

    char *buffer = malloc(MAX_SIGNATURE);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        fclose(file);
        return -1;
    }

    int found = 0;
    while (fread(buffer, 1, MAX_SIGNATURE, file) > 0) {
        for (int i = 0; i < signatureCount; i++) {
            if (strstr(buffer, signatures[i].signature) != NULL) {
                printf("Virus found in %s: %s\n", filePath, signatures[i].name);
                found = 1;
            }
        }
        fseek(file, 0, SEEK_SET); // Reset the file pointer
    }

    free(buffer);
    fclose(file);
    return found;
}

// Function to recursively scan a directory
void scanDirectory(const char *dirPath, VirusSignature *signatures, int signatureCount) {
    DIR *dir = opendir(dirPath);
    if (!dir) {
        fprintf(stderr, "Failed to open directory %s\n", dirPath);
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char fullPath[MAX_PATH];
            snprintf(fullPath, MAX_PATH, "%s/%s", dirPath, entry->d_name);

            struct stat pathStat;
            stat(fullPath, &pathStat);
            if (S_ISDIR(pathStat.st_mode)) {
                scanDirectory(fullPath, signatures, signatureCount); // Recursively scan subdirectory
            } else {
                scanFile(fullPath, signatures, signatureCount); // Scan file
            }
        }
    }

    closedir(dir);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    VirusSignature *signatures = NULL;
    int signatureCount = loadSignatures(&signatures);
    if (signatureCount < 0) {
        return EXIT_FAILURE;
    }

    scanDirectory(argv[1], signatures, signatureCount);
    free(signatures);

    return EXIT_SUCCESS;
}