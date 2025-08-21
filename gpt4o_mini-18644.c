//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_SIGNATURES 10
#define MAX_FILENAME_LENGTH 256
#define MAX_PATH_LENGTH 512

// Structure to hold a malicious file signature
typedef struct {
    char signature[MAX_FILENAME_LENGTH];
} MaliciousSignature;

// Function to initialize signatures
void initialize_signatures(MaliciousSignature* signatures) {
    strcpy(signatures[0].signature, "malware.exe");
    strcpy(signatures[1].signature, "virus.dll");
    strcpy(signatures[2].signature, "trojan.bat");
    strcpy(signatures[3].signature, "ransomware.zip");
    strcpy(signatures[4].signature, "spyware.pgm");
    // Add more signatures as needed
}

// Function to check if a file contains a malicious signature
int contains_signature(const char* filename, MaliciousSignature* signatures, int signature_count) {
    for (int i = 0; i < signature_count; i++) {
        if (strstr(filename, signatures[i].signature) != NULL) {
            return 1; // Signature found
        }
    }
    return 0; // No signature found
}

// Function to scan a directory for malicious files
void scan_directory(const char* directory, MaliciousSignature* signatures, int signature_count) {
    struct dirent* entry;
    DIR* dir = opendir(directory);

    if (dir == NULL) {
        perror("Directory cannot be opened");
        return;
    }

    printf("\nScanning directory: %s...\n", directory);

    while ((entry = readdir(dir)) != NULL) {
        // Skip special entries '.' and '..'
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char filepath[MAX_PATH_LENGTH];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            struct stat file_stat;

            if (stat(filepath, &file_stat) == 0) {
                // Check if it's a regular file
                if (S_ISREG(file_stat.st_mode)) {
                    if (contains_signature(entry->d_name, signatures, signature_count)) {
                        printf("Malicious file detected: %s\n", filepath);
                    }
                }
            }
        }
    }

    closedir(dir);
    printf("\nDirectory scan completed.\n");
}

// Main function
int main(int argc, char* argv[]) {
    // Checking if the user provided a directory to scan
    if (argc != 2) {
        printf("Usage: %s <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    MaliciousSignature signatures[MAX_SIGNATURES];
    initialize_signatures(signatures);

    // Start the scanning process
    scan_directory(argv[1], signatures, MAX_SIGNATURES);

    printf("Thank you for using our peaceful antivirus scanner. Stay safe!\n");
    return EXIT_SUCCESS;
}