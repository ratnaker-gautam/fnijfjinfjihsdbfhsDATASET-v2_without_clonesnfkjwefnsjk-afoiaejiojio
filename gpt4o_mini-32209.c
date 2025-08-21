//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH_LENGTH 1024
#define MAX_SIGNATURES 100
#define SIGNATURE_LENGTH 64

typedef struct {
    char *path;
    char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH];
    int signature_count;
} Scanner;

// Function to initialize the scanner
void init_scanner(Scanner *scanner, const char *path) {
    scanner->path = (char *)malloc(strlen(path) + 1);
    strcpy(scanner->path, path);
    scanner->signature_count = 0;
}

// Function to add a signature to the scanner
void add_signature(Scanner *scanner, const char *signature) {
    if (scanner->signature_count < MAX_SIGNATURES) {
        strncpy(scanner->signatures[scanner->signature_count], signature, SIGNATURE_LENGTH);
        scanner->signatures[scanner->signature_count][SIGNATURE_LENGTH - 1] = '\0'; // Ensure null termination
        scanner->signature_count++;
    } else {
        printf("Signature limit reached, cannot add more signatures.\n");
    }
}

// Function to check for signatures in a file
int check_file_for_signatures(const char *file_path, Scanner *scanner) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    char buffer[SIGNATURE_LENGTH];
    while (fread(buffer, sizeof(char), SIGNATURE_LENGTH, file) == SIGNATURE_LENGTH) {
        for (int i = 0; i < scanner->signature_count; i++) {
            if (memcmp(buffer, scanner->signatures[i], SIGNATURE_LENGTH) == 0) {
                fclose(file);
                return 1; // Signature found
            }
        }
        fseek(file, 0, SEEK_SET); // Reset file pointer
    }

    fclose(file);
    return 0; // No signature found
}

// Recursive function to scan directories
void scan_directory(Scanner *scanner, const char *path) {
    struct dirent *entry;
    struct stat statbuf;
    DIR *dir = opendir(path);

    if (!dir) {
        perror("Error opening directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue; // Skip current and parent directories
        }

        char new_path[MAX_PATH_LENGTH];
        snprintf(new_path, sizeof(new_path), "%s/%s", path, entry->d_name);
        
        if (stat(new_path, &statbuf) == -1) {
            perror("Could not get file status");
            continue;
        }
        
        if (S_ISDIR(statbuf.st_mode)) {
            scan_directory(scanner, new_path); // Recursive call for directories
        } else {
            if (check_file_for_signatures(new_path, scanner) == 1) {
                printf("Malicious file found: %s\n", new_path);
            }
        }
    }
    
    closedir(dir);
}

// Cleanup function to free the scanner resources
void cleanup_scanner(Scanner *scanner) {
    free(scanner->path);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Scanner scanner;
    init_scanner(&scanner, argv[1]);

    // Adding dummy signatures (for demonstration)
    add_signature(&scanner, "MALWARE1");
    add_signature(&scanner, "VIRUSX");
    add_signature(&scanner, "TROJAN!");
    
    // Scan the directory provided by user
    scan_directory(&scanner, scanner.path);
    
    // Cleanup
    cleanup_scanner(&scanner);

    return EXIT_SUCCESS;
}