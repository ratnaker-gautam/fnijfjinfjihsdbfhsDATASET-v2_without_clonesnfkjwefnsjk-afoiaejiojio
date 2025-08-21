//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LENGTH 1024
#define MAX_SIGNATURES 100
#define MAX_SIGNATURE_LENGTH 50

typedef struct {
    char name[MAX_SIGNATURE_LENGTH];
} VirusSignature;

VirusSignature signatures[MAX_SIGNATURES];
int signatureCount = 0;

void loadSignatures(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signatures file");
        exit(1);
    }
    
    while (fgets(signatures[signatureCount].name, MAX_SIGNATURE_LENGTH, file) != NULL) {
        signatures[signatureCount].name[strcspn(signatures[signatureCount].name, "\n")] = 0; // Remove newline
        signatureCount++;
        if (signatureCount >= MAX_SIGNATURES) {
            break;
        }
    }
    
    fclose(file);
}

int scanFile(const char* filepath) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Failed to open file for scanning");
        return 0;
    }

    char buffer[1024];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < signatureCount; i++) {
            if (strstr(buffer, signatures[i].name) != NULL) {
                printf("Virus found in file: %s | Signature: %s\n", filepath, signatures[i].name);
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    return 0;
}

void scanDirectory(const char* dirname) {
    struct dirent *entry;
    DIR *dp = opendir(dirname);

    if (dp == NULL) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_type == DT_DIR) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                char newDir[MAX_PATH_LENGTH];
                snprintf(newDir, sizeof(newDir), "%s/%s", dirname, entry->d_name);
                scanDirectory(newDir);
            }
        } else {
            char filePath[MAX_PATH_LENGTH];
            snprintf(filePath, sizeof(filePath), "%s/%s", dirname, entry->d_name);
            scanFile(filePath);
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <signatures_file> <directory_to_scan>\n", argv[0]);
        return 1;
    }

    loadSignatures(argv[1]);
    printf("Loaded %d signatures.\n", signatureCount);

    scanDirectory(argv[2]);

    printf("Scanning completed.\n");
    return 0;
}