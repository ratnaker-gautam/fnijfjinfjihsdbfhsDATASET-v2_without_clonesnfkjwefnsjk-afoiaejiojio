//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define HASH_SIZE 256
#define MAX_PATH 1024
#define SIGNATURE_FILE "virus_signatures.txt"

typedef struct VirusSignature {
    char name[50];
    char hash[65]; // Assuming SHA256 hash
} VirusSignature;

int load_signatures(VirusSignature signatures[], const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open signature file");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%49s %64s", signatures[count].name, signatures[count].hash) == 2) {
        count++;
    }
    fclose(file);
    return count;
}

void compute_file_hash(const char *filepath, char *hash_output) {
    unsigned char hash[32];
    char command[MAX_PATH + 40];

    // Using SHA256 to compute hash
    snprintf(command, sizeof(command), "sha256sum '%s' | awk '{ print $1 }'", filepath);
    FILE *fp = popen(command, "r");
    if (fp) {
        fgets(hash_output, 65, fp);
        pclose(fp);
    } else {
        perror("Could not compute file hash");
        strcpy(hash_output, "ERROR");
    }
}

int is_virus(const char *file_hash, VirusSignature *signatures, int signature_count) {
    for (int i = 0; i < signature_count; i++) {
        if (strcmp(file_hash, signatures[i].hash) == 0) {
            printf("Virus detected: %s\n", signatures[i].name);
            return 1;
        }
    }
    return 0;
}

void scan_directory(const char *directory, VirusSignature *signatures, int signature_count) {
    struct dirent *entry;
    DIR *dp = opendir(directory);

    if (!dp) {
        perror("Could not open directory");
        return;
    }

    char filepath[MAX_PATH];
    while ((entry = readdir(dp))) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            snprintf(filepath, sizeof(filepath), "%s/%s", directory, entry->d_name);
            struct stat path_stat;
            stat(filepath, &path_stat);
            if (S_ISDIR(path_stat.st_mode)) {
                scan_directory(filepath, signatures, signature_count); // Recursively scan
            } else {
                char hash_output[65];
                compute_file_hash(filepath, hash_output);
                // Only proceed if no error in hash computation
                if (strcmp(hash_output, "ERROR") != 0 && is_virus(hash_output, signatures, signature_count)) {
                    printf("Infected file: %s\n", filepath);
                }
            }
        }
    }
    closedir(dp);
}

int main() {
    VirusSignature signatures[HASH_SIZE];
    int signature_count = load_signatures(signatures, SIGNATURE_FILE);

    if (signature_count > 0) {
        printf("Loaded %d virus signatures.\n", signature_count);
        char path[MAX_PATH];

        printf("Enter the directory to scan: ");
        fgets(path, sizeof(path), stdin);
        path[strcspn(path, "\n")] = 0; // Remove newline

        scan_directory(path, signatures, signature_count);
    } else {
        printf("No virus signatures loaded. Scan aborted.\n");
    }

    return 0;
}