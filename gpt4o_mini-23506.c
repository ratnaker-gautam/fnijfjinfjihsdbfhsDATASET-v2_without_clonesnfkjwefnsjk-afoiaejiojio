//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>

#define MAX_SIGNATURES 10
#define MAX_FILENAME_LEN 256
#define MAX_PATH_LEN 512

// Function to read the signatures from a file
void load_signatures(char signatures[][32], int *count) {
    FILE *file = fopen("signatures.txt", "r");
    if (!file) {
        perror("Error opening signatures file");
        exit(EXIT_FAILURE);
    }
    
    *count = 0;
    while (*count < MAX_SIGNATURES && fgets(signatures[*count], 32, file)) {
        signatures[*count][strcspn(signatures[*count], "\n")] = '\0'; // Remove newline
        (*count)++;
    }
    fclose(file);
}

// Function to scan a file for known signatures
int scan_file(const char *filename, char signatures[][32], int count) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return 0;
    }

    char buffer[1024];
    int found = 0;
    
    // Read file in chunks and search for signatures
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < count; i++) {
            if (strstr(buffer, signatures[i]) != NULL) {
                found = 1;
                printf("Signature %s found in file %s\n", signatures[i], filename);
            }
        }
    }
    
    fclose(file);
    return found;
}

// Function to scan a directory for files
void scan_directory(const char *directory, char signatures[][32], int count) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (dp == NULL) {
        perror("Error opening directory");
        return;
    }

    while ((entry = readdir(dp))) {
        if (entry->d_type == DT_REG) { // Regular file
            char filepath[MAX_PATH_LEN];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            scan_file(filepath, signatures, count);
        } else if (entry->d_type == DT_DIR) { // Directory
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                char subdirectory[MAX_PATH_LEN];
                snprintf(subdirectory, sizeof(subdirectory), "%s/%s", directory, entry->d_name);
                scan_directory(subdirectory, signatures, count);
            }
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    char signatures[MAX_SIGNATURES][32];
    int signature_count;
    
    // Load signatures
    load_signatures(signatures, &signature_count);
    
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Scan the specified directory
    scan_directory(argv[1], signatures, signature_count);
    
    return EXIT_SUCCESS;
}