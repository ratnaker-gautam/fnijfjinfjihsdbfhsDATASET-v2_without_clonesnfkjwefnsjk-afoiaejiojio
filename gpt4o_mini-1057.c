//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

// Define a structure to represent a virus signature
typedef struct {
    char name[50];
    unsigned char hex[32]; // Assuming max 32 bytes for the signature
    int hex_length;
} VirusSignature;

// Function to load virus signatures from a file
int load_signatures(const char *filename, VirusSignature *signatures) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open signature file");
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%49s %32s", signatures[count].name, signatures[count].hex) == 2) {
        signatures[count].hex_length = strlen((char *)signatures[count].hex);
        count++;
    }
    fclose(file);
    return count;
}

// Function to scan a file for virus signatures
int scan_file(const char *filename, VirusSignature *signatures, int sig_count) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file for scanning");
        return 0; // Consider file as clean
    }

    unsigned char buffer[4096];
    size_t read_size;

    while ((read_size = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < sig_count; i++) {
            if (read_size >= signatures[i].hex_length) {
                for (size_t j = 0; j <= read_size - signatures[i].hex_length; j++) {
                    if (memcmp(&buffer[j], signatures[i].hex, signatures[i].hex_length) == 0) {
                        printf("Virus found in file: %s - Signature: %s\n", filename, signatures[i].name);
                        fclose(file);
                        return 1; // Virus found
                    }
                }
            }
        }
    }
    fclose(file);
    return 0; // No virus found
}

// Function to recursively scan a directory
void scan_directory(const char *directory, VirusSignature *signatures, int sig_count) {
    struct dirent *entry;
    struct stat statbuf;
    DIR *dir = opendir(directory);

    if (!dir) {
        perror("Unable to open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char filepath[512];
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);

            if (stat(filepath, &statbuf) == 0) {
                if (S_ISDIR(statbuf.st_mode)) {
                    scan_directory(filepath, signatures, sig_count); // Recursive scan
                } else {
                    scan_file(filepath, signatures, sig_count); // File scan
                }
            }
        }
    }
    closedir(dir);
}

// Main function to drive the scanner
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <signature_file> <directory_to_scan>\n", argv[0]);
        return 1;
    }

    VirusSignature signatures[100]; // Limiting to 100 signatures
    int sig_count = load_signatures(argv[1], signatures);
    if (sig_count < 0) {
        return 1; // Error loading signatures
    }

    printf("Loaded %d virus signatures.\n", sig_count);
    scan_directory(argv[2], signatures, sig_count);

    printf("Scanning complete. Thank you for using this antivirus scanner!\n");
    return 0;
}