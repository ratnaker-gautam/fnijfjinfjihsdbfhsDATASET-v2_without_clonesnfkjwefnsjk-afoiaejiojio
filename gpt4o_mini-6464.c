//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define MAX_SIGNATURES 10
#define MAX_SIGNATURE_LENGTH 50
#define MAX_FILENAME_LENGTH 256
#define MAX_FILES 500

// Function prototypes
void loadSignatures(char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]);
int scanFile(const char *filename, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]);
void scanDirectory(const char *directory, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]);

int main() {
    char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH];
    
    printf("🦠 Welcome to SimpleAV - Your Friendly Antivirus Scanner! 🦠\n");
    loadSignatures(signatures);
    
    char directory[MAX_FILENAME_LENGTH];
    printf("Enter the directory to scan: ");
    scanf("%s", directory);
    
    printf("🔍 Scanning the directory: %s...\n", directory);
    scanDirectory(directory, signatures);
    
    printf("🕵️‍♂️ Scan completed! You're all set! 🌟\n");
    return 0;
}

void loadSignatures(char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]) {
    // Example known malware signatures
    strcpy(signatures[0], "malware_signature_1");
    strcpy(signatures[1], "malware_signature_2");
    strcpy(signatures[2], "virus_signature_1");
    strcpy(signatures[3], "virus_signature_2");
    strcpy(signatures[4], "trojan_signature_1");
    // Fill in if you want more!
    printf("🔑 Loaded malware signatures successfully!\n");
}

int scanFile(const char *filename, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    char buffer[1024];

    if (file == NULL) {
        perror("Error opening file");
        return 0;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; i < MAX_SIGNATURES; i++) {
            if (strstr(buffer, signatures[i])) {
                printf("🚨 Warning! Detected %s in file: %s\n", signatures[i], filename);
                fclose(file);
                return 1; // Malicious content found!
            }
        }
    }
    
    fclose(file);
    printf("✅ File scanned successfully, no threats found: %s\n", filename);
    return 0; // No malicious content found!
}

void scanDirectory(const char *directory, char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH]) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (dp == NULL) {
        perror("Error opening directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        // Skip the . and .. directory entries
        if (entry->d_name[0] == '.') {
            continue;
        }

        char filepath[MAX_FILENAME_LENGTH];
        snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);

        if (entry->d_type == DT_DIR) {
            // Recurse into the directory
            printf("📁 Scanning subdirectory: %s\n", filepath);
            scanDirectory(filepath, signatures);
        } else {
            // Scan the file
            scanFile(filepath, signatures);
        }
    }
    
    closedir(dp);
}