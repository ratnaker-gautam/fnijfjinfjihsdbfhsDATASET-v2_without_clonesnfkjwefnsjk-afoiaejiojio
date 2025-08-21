//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_SIGNATURES 100
#define MAX_SIGNATURE_LENGTH 64
#define BUFFER_SIZE 8192

// Structure to hold malware signatures
typedef struct {
    char signatures[MAX_SIGNATURES][MAX_SIGNATURE_LENGTH];
    int count;
} SignatureDB;

// Function to read malware signatures from a file
void load_signatures(const char *filename, SignatureDB *db) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signature file");
        exit(EXIT_FAILURE);
    }
    
    db->count = 0;
    while (fgets(db->signatures[db->count], MAX_SIGNATURE_LENGTH, file) && db->count < MAX_SIGNATURES) {
        // Remove newline character
        db->signatures[db->count][strcspn(db->signatures[db->count], "\n")] = '\0';
        db->count++;
    }
    
    fclose(file);
}

// Function to check if a buffer contains a malicious signature
int contains_signature(const char *buffer, SignatureDB *db) {
    for (int i = 0; i < db->count; i++) {
        if (strstr(buffer, db->signatures[i]) != NULL) {
            return 1; // Signature found
        }
    }
    return 0; // No signature found
}

// Function to scan a file for malware
void scan_file(const char *filepath, SignatureDB *db) {
    FILE *file = fopen(filepath, "rb");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytesRead;
    int malware_found = 0;
    
    while ((bytesRead = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
        if (contains_signature(buffer, db)) {
            malware_found = 1;
            break;
        }
    }
    
    fclose(file);
    
    if (malware_found) {
        printf("Malware detected in: %s\n", filepath);
    } else {
        printf("No malware found in: %s\n", filepath);
    }
}

// Function to recursively scan a directory
void scan_directory(const char *path, SignatureDB *db) {
    struct dirent *entry;
    struct stat statbuf;
    DIR *dir = opendir(path);
    
    if (!dir) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char fullpath[1024];
            snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
            stat(fullpath, &statbuf);

            if (S_ISDIR(statbuf.st_mode)) {
                scan_directory(fullpath, db); // Recurse into subdirectory
            } else if (S_ISREG(statbuf.st_mode)) {
                scan_file(fullpath, db); // Scan the file
            }
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <signature_file> <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    SignatureDB db;
    load_signatures(argv[1], &db);
    scan_directory(argv[2], &db);

    return EXIT_SUCCESS;
}