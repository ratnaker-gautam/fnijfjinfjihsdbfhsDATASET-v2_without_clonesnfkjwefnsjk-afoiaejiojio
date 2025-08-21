//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH          1024
#define MAX_SIGNATURES    100
#define MAX_SIGNATURE_LEN 50

typedef struct {
    char signature[MAX_SIGNATURE_LEN];
} VirusSignature;

VirusSignature signatures[MAX_SIGNATURES];
int signature_count = 0;

void load_signatures(const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        perror("Could not open signature file");
        exit(EXIT_FAILURE);
    }

    while (fgets(signatures[signature_count].signature, MAX_SIGNATURE_LEN, file) != NULL) {
        // Remove newline character if exists
        signatures[signature_count].signature[strcspn(signatures[signature_count].signature, "\n")] = 0;
        signature_count++;
    }

    fclose(file);
}

void search_for_viruses(const char *file_path) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char *buffer = malloc(4096); // Buffer for reading file
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(file);
        return;
    }

    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, 4096, file)) > 0) {
        for (int i = 0; i < signature_count; i++) {
            if (strstr(buffer, signatures[i].signature) != NULL) {
                printf("Virus found: %s in file: %s\n", signatures[i].signature, file_path);
                break; // No need to check for more signatures on this file
            }
        }
    }

    free(buffer);
    fclose(file);
}

void scan_directory(const char *dir_path) {
    struct dirent *entry;
    DIR *dir = opendir(dir_path);

    if (!dir) {
        perror("Could not open directory");
        return;
    }

    char full_path[MAX_PATH];
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue; // Skip hidden files and directories

        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
        struct stat path_stat;
        stat(full_path, &path_stat);

        if (S_ISDIR(path_stat.st_mode)) {
            scan_directory(full_path); // Recurse into directory
        } else {
            search_for_viruses(full_path); // Check the file for viruses
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <signature_file> <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_signatures(argv[1]);
    scan_directory(argv[2]);

    return EXIT_SUCCESS;
}