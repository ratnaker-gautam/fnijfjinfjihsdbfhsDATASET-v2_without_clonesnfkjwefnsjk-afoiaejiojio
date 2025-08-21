//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define MAX_BUFFER 1024
#define MAX_SIGNATURES 10
#define MAX_SIGNATURE_LENGTH 256

// Function declarations
void scan_directory(const char *directory);
int contains_signature(const char *filename, const char *signature);
void load_signatures(char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]);

int main(int argc, char *argv[]) {
    // Check for directory argument
    if (argc != 2) {
        printf("Usage: %s <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load virus signatures
    char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH];
    load_signatures(signatures);

    // Scan the provided directory
    scan_directory(argv[1]);

    return EXIT_SUCCESS;
}

// Function that scans a directory for files
void scan_directory(const char *directory) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (dp == NULL) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dp))) {
        // Skip the current (.) and parent (..) directories
        if (entry->d_name[0] == '.') {
            continue;
        }

        // Create full path for the file
        char filepath[MAX_BUFFER];
        snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);

        // Check if it is a file
        if (entry->d_type == DT_REG) {
            printf("Scanning file: %s\n", filepath);
            // Check for virus signatures
            char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH];
            load_signatures(signatures);
            
            for (int i = 0; i < MAX_SIGNATURES; i++) {
                if (contains_signature(filepath, signatures[i])) {
                    printf("Virus detected in file: %s (Signature: %s)\n", filepath, signatures[i]);
                }
            }
        } else if (entry->d_type == DT_DIR) {
            // If it is a directory, recursively scan it
            scan_directory(filepath);
        }
    }

    closedir(dp);
}

// Function to check if a file contains a specific virus signature
int contains_signature(const char *filename, const char *signature) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return 0;
    }

    char buffer[MAX_BUFFER];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strstr(buffer, signature) != NULL) {
            fclose(file);
            return 1; // Virus signature found
        }
    }

    fclose(file);
    return 0; // No signature found
}

// Function to load virus signatures (for demonstration purposes, hardcoded in this example)
void load_signatures(char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]) {
    strcpy(signatures[0], "VIRUS_SIGNATURE_1");
    strcpy(signatures[1], "MALWARE_SIGNATURE_2");
    strcpy(signatures[2], "TROJAN_SIGNATURE_3");
    strcpy(signatures[3], "WORM_SIGNATURE_4");
    strcpy(signatures[4], "RANSOMWARE_SIGNATURE_5");
    strcpy(signatures[5], "SPYWARE_SIGNATURE_6");
    strcpy(signatures[6], "ADWARE_SIGNATURE_7");
    strcpy(signatures[7], "ROOTKIT_SIGNATURE_8");
    strcpy(signatures[8], "PHISHING_SIGNATURE_9");
    strcpy(signatures[9], "BOTNET_SIGNATURE_10");
}