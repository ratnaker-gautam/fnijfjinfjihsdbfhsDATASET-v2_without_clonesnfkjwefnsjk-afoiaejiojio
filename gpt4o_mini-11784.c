//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LENGTH 1024
#define MAX_SIG_LENGTH 256
#define MAX_VIRUS_LIST_SIZE 50

// Structure to hold virus signatures
typedef struct {
    char name[MAX_SIG_LENGTH];
    unsigned char sig[16]; // Assuming virus signature is 16 bytes
} VirusSignature;

// Global array to hold defined virus signatures
VirusSignature virusList[MAX_VIRUS_LIST_SIZE];
int virusCount = 0;

// Function to add a virus signature
void addVirusSignature(const char *name, const unsigned char *signature) {
    if (virusCount < MAX_VIRUS_LIST_SIZE) {
        strncpy(virusList[virusCount].name, name, MAX_SIG_LENGTH);
        memcpy(virusList[virusCount].sig, signature, 16);
        virusCount++;
    }
}

// Function to check for viruses in a file
int checkFile(const char *filePath) {
    FILE *file = fopen(filePath, "rb");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    unsigned char buffer[16];
    fread(buffer, sizeof(unsigned char), 16, file);
    fclose(file);

    for (int i = 0; i < virusCount; i++) {
        if (memcmp(buffer, virusList[i].sig, 16) == 0) {
            printf("Alert: Virus found in file '%s' - %s\n", filePath, virusList[i].name);
            return 1; // Virus found
        }
    }
    return 0; // No virus found
}

// Function to scan a directory for files
void scanDirectory(const char *dirPath) {
    DIR *dir = opendir(dirPath);
    struct dirent *entry;

    if (dir == NULL) {
        perror("Could not open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_DIR) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                char subDirPath[MAX_PATH_LENGTH];
                snprintf(subDirPath, sizeof(subDirPath), "%s/%s", dirPath, entry->d_name);
                scanDirectory(subDirPath); // Recursive scan
            }
        } else if (entry->d_type == DT_REG) {
            char filePath[MAX_PATH_LENGTH];
            snprintf(filePath, sizeof(filePath), "%s/%s", dirPath, entry->d_name);
            checkFile(filePath); // Scan file for viruses
        }
    }
    closedir(dir);
}

// Function to initialize virus signatures
void initializeVirusSignatures() {
    // Example signatures (in real-life scenario, these should be actual virus signatures)
    unsigned char virus1_sig[16] = {0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x02, 0x03, 0x04,
                                     0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C};
    addVirusSignature("Virus1", virus1_sig);

    unsigned char virus2_sig[16] = {0xCA, 0xFE, 0xBA, 0xBE, 0xFE, 0xED, 0xFA, 0xCE,
                                     0x0D, 0x0A, 0x0D, 0x0A, 0xDE, 0xADC, 0x0D, 0x0E};
    addVirusSignature("Virus2", virus2_sig);
}

int main(int argc, char *argv[]) {
    printf("🔍 Sherlock Holmes Antivirus Scanner 🔍\n");

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory to scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    initializeVirusSignatures();
    printf("Initializing scanning of directory: %s\n", argv[1]);
    
    // Start scanning
    scanDirectory(argv[1]);

    printf("Scan completed. Proceed with caution!\n");
    return EXIT_SUCCESS;
}