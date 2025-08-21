//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define MAX_VIRUSES 100
#define FILENAME_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    unsigned char *signature;
    size_t sig_size;
} Virus;

Virus virus_db[MAX_VIRUSES];
int virus_count = 0;

void load_viruses() {
    // This can be expanded to read from a file or database
    strcpy(virus_db[0].name, "EICAR");
    unsigned char eicar_sig[] = { 0x68, 0x65, 0x6c, 0x6c, 0x6f, 0x20, 0x74, 0x68, 0x65, 0x72, 0x65 };
    virus_db[0].signature = eicar_sig;
    virus_db[0].sig_size = sizeof(eicar_sig);

    // Add more virus signatures as needed
    virus_count = 1;
}

void scan_file(const char *file_path) {
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    unsigned char buffer[BUFFER_SIZE];
    while (!feof(file)) {
        size_t bytes_read = fread(buffer, 1, BUFFER_SIZE, file);
        
        for (int i = 0; i < virus_count; i++) {
            if (bytes_read >= virus_db[i].sig_size) {
                for (size_t j = 0; j <= bytes_read - virus_db[i].sig_size; j++) {
                    if (memcmp(&buffer[j], virus_db[i].signature, virus_db[i].sig_size) == 0) {
                        printf("Virus found in file: %s\n", file_path);
                        printf("Virus name: %s\n", virus_db[i].name);
                        fclose(file);
                        return;
                    }
                }
            }
        }
    }

    fclose(file);
}

void scan_directory(const char *dir_path) {
    struct dirent *entry;
    struct stat entry_stat;
    DIR *dir = opendir(dir_path);
    
    if (!dir) {
        perror("Error opening directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") && strcmp(entry->d_name, "..")) {
            char full_path[FILENAME_LENGTH];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);

            if (stat(full_path, &entry_stat) == 0) {
                if (S_ISDIR(entry_stat.st_mode)) {
                    scan_directory(full_path); // Recurse into directory
                } else if (S_ISREG(entry_stat.st_mode)) {
                    scan_file(full_path); // Scan file
                }
            } else {
                perror("Error getting file stats");
            }
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory-to-scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_viruses(); // Load predefined viruses
    scan_directory(argv[1]); // Start scanning

    printf("Scan complete.\n");
    return EXIT_SUCCESS;
}