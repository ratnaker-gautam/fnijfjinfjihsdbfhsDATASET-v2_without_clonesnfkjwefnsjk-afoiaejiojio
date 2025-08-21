//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fnmatch.h>

#define MAX_PATH_LENGTH 4096
#define MAX_SIGNATURE_LENGTH 256
#define MAX_SIGNATURES 100

typedef struct {
    char name[MAX_SIGNATURE_LENGTH];
} VirusSignature;

typedef struct {
    VirusSignature signatures[MAX_SIGNATURES];
    int count;
} SignatureDatabase;

void load_signatures(SignatureDatabase *db) {
    FILE *file = fopen("signatures.txt", "r");
    if (!file) {
        perror("Failed to open signatures file");
        exit(EXIT_FAILURE);
    }
    db->count = 0;
    while (fgets(db->signatures[db->count].name, MAX_SIGNATURE_LENGTH, file) && db->count < MAX_SIGNATURES) {
        db->signatures[db->count].name[strcspn(db->signatures[db->count].name, "\n")] = 0; // Remove newline
        db->count++;
    }
    fclose(file);
}

int is_file_infected(const char *file_path, SignatureDatabase *db) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        perror("Could not open file for scanning");
        return 0; // Assume not infected for unreadable files
    }

    char *buffer = NULL;
    long file_size;
    size_t bytes_read;

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    buffer = (char *)malloc(file_size);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        fclose(file);
        return 0;
    }

    bytes_read = fread(buffer, 1, file_size, file);
    fclose(file);

    if (bytes_read != file_size) {
        perror("Failed to read file completely");
        free(buffer);
        return 0; // Assume not infected for unreadable files
    }

    for (int i = 0; i < db->count; i++) {
        if (strstr(buffer, db->signatures[i].name) != NULL) {
            free(buffer);
            return 1; // Infected
        }
    }

    free(buffer);
    return 0; // Not infected
}

void scan_directory(const char *dir_path, SignatureDatabase *db) {
    struct dirent *entry;
    struct stat statbuf;
    DIR *dir = opendir(dir_path);

    if (dir == NULL) {
        perror("Failed to open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        char path[MAX_PATH_LENGTH];

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue; // Skip current and parent directories
        }

        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);

        if (stat(path, &statbuf) == -1) {
            perror("Failed to get file stats");
            continue;
        }

        if (S_ISDIR(statbuf.st_mode)) {
            scan_directory(path, db); // Recursive call for directories
        } else if (S_ISREG(statbuf.st_mode)) {
            if (is_file_infected(path, db)) {
                printf("Infected file found: %s\n", path);
            }
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    SignatureDatabase db;
    
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    load_signatures(&db);
    scan_directory(argv[1], &db);

    return EXIT_SUCCESS;
}