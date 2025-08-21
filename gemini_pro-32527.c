//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_FILE_SIZE 102400 // 100 KB
#define MAX_SIGNATURE_SIZE 1024 // 1 KB

// Data structures
typedef struct {
    char *name;
    char *signature;
} VirusSignature;

// Function prototypes
int loadSignatures(VirusSignature **signatures, int *numSignatures);
int scanFile(FILE *fp, VirusSignature *signatures, int numSignatures);
void printResults(int numInfectedFiles);

// Main function
int main() {
    // Load virus signatures
    VirusSignature *signatures;
    int numSignatures;
    if (loadSignatures(&signatures, &numSignatures) != 0) {
        fprintf(stderr, "Error loading virus signatures\n");
        return EXIT_FAILURE;
    }

    // Scan files for viruses
    int numInfectedFiles = 0;
    char filename[100];
    while (1) {
        printf("Enter filename (or 'quit' to exit): ");
        scanf("%s", filename);

        if (strcmp(filename, "quit") == 0) {
            break;
        }

        FILE *fp = fopen(filename, "rb");
        if (fp == NULL) {
            fprintf(stderr, "Error opening file %s\n", filename);
            continue;
        }

        if (scanFile(fp, signatures, numSignatures) != 0) {
            numInfectedFiles++;
        }

        fclose(fp);
    }

    // Print results
    printResults(numInfectedFiles);

    // Free memory
    for (int i = 0; i < numSignatures; i++) {
        free(signatures[i].name);
        free(signatures[i].signature);
    }
    free(signatures);

    return EXIT_SUCCESS;
}

// Function to load virus signatures
int loadSignatures(VirusSignature **signatures, int *numSignatures) {
    // Open file
    FILE *fp = fopen("signatures.txt", "r");
    if (fp == NULL) {
        return -1;
    }

    // Count number of signatures
    char line[MAX_SIGNATURE_SIZE];
    *numSignatures = 0;
    while (fgets(line, MAX_SIGNATURE_SIZE, fp) != NULL) {
        if (line[0] == '#') {
            continue;
        }
        (*numSignatures)++;
    }

    // Allocate memory for signatures
    *signatures = malloc(*numSignatures * sizeof(VirusSignature));
    if (*signatures == NULL) {
        return -1;
    }

    // Read signatures
    rewind(fp);
    int i = 0;
    while (fgets(line, MAX_SIGNATURE_SIZE, fp) != NULL) {
        if (line[0] == '#') {
            continue;
        }

        // Parse signature
        char *name = strtok(line, ":");
        char *signature = strtok(NULL, ":");

        // Store signature
        (*signatures)[i].name = strdup(name);
        (*signatures)[i].signature = strdup(signature);

        i++;
    }

    // Close file
    fclose(fp);

    return 0;
}

// Function to scan a file for viruses
int scanFile(FILE *fp, VirusSignature *signatures, int numSignatures) {
    // Get file size
    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    // Read file contents
    char *buffer = malloc(fileSize);
    if (buffer == NULL) {
        return -1;
    }
    fread(buffer, 1, fileSize, fp);

    // Scan file for signatures
    int foundVirus = 0;
    for (int i = 0; i < numSignatures; i++) {
        char *signature = signatures[i].signature;
        int signatureLength = strlen(signature);

        for (int j = 0; j < fileSize - signatureLength + 1; j++) {
            if (memcmp(buffer + j, signature, signatureLength) == 0) {
                printf("Found virus: %s\n", signatures[i].name);
                foundVirus = 1;
                break;
            }
        }
    }

    // Free memory
    free(buffer);

    // Return result
    return foundVirus;
}

// Function to print results
void printResults(int numInfectedFiles) {
    if (numInfectedFiles == 0) {
        printf("No viruses found\n");
    } else {
        printf("%d infected files found\n", numInfectedFiles);
    }
}