//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH 1024
#define MAX_SIGNATURES 100
#define SIGNATURE_SIZE 32

typedef struct {
    char name[MAX_SIGNATURES][SIGNATURE_SIZE];
    int count;
} SignatureDatabase;

void load_signatures(SignatureDatabase *db) {
    // In a real implementation, signatures could be loaded from a file.
    // For this example, we will use a hardcoded set of signatures.
    
    strcpy(db->name[0], "virus_signature_1");
    strcpy(db->name[1], "malware_signature_1");
    strcpy(db->name[2], "trojan_signature_1");
    db->count = 3;
}

void scanner(const char *path, SignatureDatabase *db) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_info;
    char full_path[MAX_PATH];
    FILE *file;
    char buffer[4096];
    
    if (!(dir = opendir(path))) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
        if (stat(full_path, &file_info) == -1) {
            perror("stat");
            continue;
        }

        if (S_ISDIR(file_info.st_mode)) {
            scanner(full_path, db); // Recursively scan directories
        } else if (S_ISREG(file_info.st_mode)) {
            printf("Scanning file: %s\n", full_path);
            file = fopen(full_path, "r");
            if (file) {
                size_t bytesRead;
                while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
                    for (int i = 0; i < db->count; i++) {
                        if (strstr(buffer, db->name[i])) {
                            printf("Virus detected! File: %s, Signature: %s\n", full_path, db->name[i]);
                            break;
                        }
                    }
                }
                fclose(file);
            } else {
                perror("fopen");
            }
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    SignatureDatabase db;
    load_signatures(&db);
    printf("Loaded %d signatures.\n", db.count);
    
    scanner(argv[1], &db);
    
    return EXIT_SUCCESS;
}