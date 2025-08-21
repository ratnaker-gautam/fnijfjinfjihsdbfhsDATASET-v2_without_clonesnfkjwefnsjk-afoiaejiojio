//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_BUFFER_SIZE 1024
#define SIGNATURE_COUNT 3
#define SIGNATURE_LENGTH 20

// Function to check if a signature is present in the file content
int check_signature(const char *content, const char *signature) {
    return strstr(content, signature) != NULL;
}

// Function to scan a file for malicious signatures
void scan_file(const char *filename, const char signatures[SIGNATURE_COUNT][SIGNATURE_LENGTH]) {
    FILE *file = fopen(filename, "r");
    char buffer[FILE_BUFFER_SIZE];
    int found = 0;

    if (file == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return;
    }

    // Read file content into buffer
    while (fgets(buffer, FILE_BUFFER_SIZE, file) != NULL) {
        for (int i = 0; i < SIGNATURE_COUNT; i++) {
            if (check_signature(buffer, signatures[i])) {
                printf("Malicious signature '%s' found in file %s.\n", signatures[i], filename);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No malicious signatures found in file %s.\n", filename);
    }

    fclose(file);
}

// Function to initialize the signatures
void initialize_signatures(char signatures[SIGNATURE_COUNT][SIGNATURE_LENGTH]) {
    strncpy(signatures[0], "malware", SIGNATURE_LENGTH);
    strncpy(signatures[1], "virus", SIGNATURE_LENGTH);
    strncpy(signatures[2], "trojan", SIGNATURE_LENGTH);
}

// Main function
int main(int argc, char *argv[]) {
    char signatures[SIGNATURE_COUNT][SIGNATURE_LENGTH];
    
    // Initialize malicious signatures
    initialize_signatures(signatures);

    // Check if sufficient arguments are provided
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Scan each provided file for malicious signatures
    for (int i = 1; i < argc; i++) {
        printf("Scanning file: %s\n", argv[i]);
        scan_file(argv[i], signatures);
    }

    return EXIT_SUCCESS;
}