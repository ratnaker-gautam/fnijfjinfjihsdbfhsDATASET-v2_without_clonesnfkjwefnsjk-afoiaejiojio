//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_FILE_PATH 1024
#define MAX_SIG_LENGTH 256
#define MAX_SIG_FILE 10

typedef struct {
    char signature[MAX_SIG_LENGTH];
} VirusSignature;

VirusSignature virus_signatures[MAX_SIG_FILE];
int total_signatures = 0;

void load_signatures(const char *file_path) {
    FILE *sig_file = fopen(file_path, "r");
    if (sig_file == NULL) {
        perror("Error loading signatures");
        exit(EXIT_FAILURE);
    }

    while (fgets(virus_signatures[total_signatures].signature, MAX_SIG_LENGTH, sig_file)) {
        virus_signatures[total_signatures].signature[strcspn(virus_signatures[total_signatures].signature, "\n")] = 0; // Remove newline
        total_signatures++;
        if (total_signatures >= MAX_SIG_FILE) break;
    }
    fclose(sig_file);
}

int scan_file(const char *file_path) {
    char *buffer = NULL;
    long file_size;
    FILE *file = fopen(file_path, "rb");

    if (!file) {
        perror("Error opening file for scanning");
        return 0;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    buffer = malloc(file_size);
    if (buffer == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return 0;
    }

    fread(buffer, 1, file_size, file);
    fclose(file);

    for (int i = 0; i < total_signatures; i++) {
        if (strstr(buffer, virus_signatures[i].signature) != NULL) {
            free(buffer);
            return 1; // Virus found
        }
    }

    free(buffer);
    return 0; // No virus found
}

void scan_directory(const char *dir_path) {
    DIR *dir;
    struct dirent *ent;
    struct stat file_stat;

    if ((dir = opendir(dir_path)) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            char full_path[MAX_FILE_PATH];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, ent->d_name);

            if (strcmp(ent->d_name, ".") != 0 && strcmp(ent->d_name, "..") != 0) {
                if (stat(full_path, &file_stat) == 0) {
                    if (S_ISDIR(file_stat.st_mode)) {
                        scan_directory(full_path); // Recursively scan directories
                    } else if (S_ISREG(file_stat.st_mode)) {
                        printf("Scanning file: %s\n", full_path);
                        if (scan_file(full_path)) {
                            printf("Virus detected in: %s!\n", full_path);
                        }
                    }
                }
            }
        }
        closedir(dir);
    } else {
        perror("Could not open directory");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <signature_file> <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_signatures(argv[1]);
    printf("Loaded %d virus signatures.\n", total_signatures);

    scan_directory(argv[2]);
    printf("Scanning completed.\n");

    return EXIT_SUCCESS;
}