//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 1024
#define MAX_SIG 128

// Structure to hold virus signature
typedef struct {
    char name[MAX_SIG];
    char signature[MAX_SIG];
} VirusSignature;

// Function declarations
void loadVirusSignatures(VirusSignature **signatures, int *count);
int scanFile(const char *filename, VirusSignature *signatures, int sigCount);
void scanDirectory(const char *dirPath, VirusSignature *signatures, int sigCount);

int main() {
    VirusSignature *signatures = NULL;
    int sigCount = 0;

    // Load virus signatures from file
    loadVirusSignatures(&signatures, &sigCount);
    
    if (sigCount == 0) {
        printf("No virus signatures loaded.\n");
        return 1;
    }

    // Specify the directory to scan
    const char *dirPath = ".";
    printf("Scanning directory: %s\n", dirPath);
    scanDirectory(dirPath, signatures, sigCount);

    // Cleanup
    free(signatures);
    return 0;
}

void loadVirusSignatures(VirusSignature **signatures, int *count) {
    FILE *file = fopen("viruses.txt", "r");
    if (!file) {
        perror("Failed to open virus signatures file");
        return;
    }

    *signatures = malloc(100 * sizeof(VirusSignature)); // Allocate space for 100 signatures
    if (!*signatures) {
        perror("Memory allocation failed");
        fclose(file);
        return;
    }

    int n = 0;
    while (fscanf(file, "%s %s", (*signatures)[n].name, (*signatures)[n].signature) == 2) {
        n++;
        if (n >= 100) break; // Limit to 100 signatures
    }
    fclose(file);
    *count = n;
}

int scanFile(const char *filename, VirusSignature *signatures, int sigCount) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file for scanning");
        return 0;
    }

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *buffer = malloc(fileSize);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return 0;
    }

    fread(buffer, 1, fileSize, file);
    fclose(file);

    int found = 0;
    for (int i = 0; i < sigCount; i++) {
        if (memmem(buffer, fileSize, signatures[i].signature, strlen(signatures[i].signature)) != NULL) {
            printf("Virus detected: %s in file: %s\n", signatures[i].name, filename);
            found = 1;
        }
    }

    free(buffer);
    return found;
}

void scanDirectory(const char *dirPath, VirusSignature *signatures, int sigCount) {
    struct dirent *entry;
    DIR *dp = opendir(dirPath);
    if (!dp) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        // Skip the '.' and '..' entries
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) 
            continue;

        char fullPath[MAX_PATH];
        snprintf(fullPath, sizeof(fullPath), "%s/%s", dirPath, entry->d_name);

        struct stat st;
        if (stat(fullPath, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                // If it's a directory, recursively scan it
                scanDirectory(fullPath, signatures, sigCount);
            } else if (S_ISREG(st.st_mode)) {
                // If it's a file, scan it
                scanFile(fullPath, signatures, sigCount);
            }
        }
    }

    closedir(dp);
}