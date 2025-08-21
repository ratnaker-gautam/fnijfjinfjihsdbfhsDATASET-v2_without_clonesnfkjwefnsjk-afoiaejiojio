//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PATH 1024
#define SIGNATURE_LENGTH 64
#define MAX_SIGNATURES 100
#define MAX_THREADS 10

// Structure to hold virus signatures
typedef struct {
    char signatures[MAX_SIGNATURES][SIGNATURE_LENGTH];
    int count;
} VirusSignatures;

// Structure to hold scanning parameters
typedef struct {
    char *path;
    VirusSignatures *signatures;
} ScanParams;

// Function to load virus signatures from a file
void load_signatures(const char *filename, VirusSignatures *virus_signatures) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open signature file");
        return;
    }

    virus_signatures->count = 0;
    while (fgets(virus_signatures->signatures[virus_signatures->count], SIGNATURE_LENGTH, file)) {
        virus_signatures->signatures[virus_signatures->count][strcspn(virus_signatures->signatures[virus_signatures->count], "\n")] = 0; // remove newline
        virus_signatures->count++;
        if (virus_signatures->count >= MAX_SIGNATURES) {
            break;
        }
    }

    fclose(file);
}

// Function to scan a file for virus signatures
void *scan_file(void *params) {
    ScanParams *scan_params = (ScanParams *)params;
    FILE *file = fopen(scan_params->path, "rb");
    if (!file) {
        perror("Could not open file");
        return NULL;
    }

    char buffer[1024];
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < scan_params->signatures->count; i++) {
            if (strstr(buffer, scan_params->signatures->signatures[i]) != NULL) {
                printf("Virus found in: %s - Signature: %s\n", scan_params->path, scan_params->signatures->signatures[i]);
            }
        }
    }

    fclose(file);
    return NULL;
}

// Function to scan a directory asynchronously
void scan_directory(const char *directory, VirusSignatures *signatures) {
    struct dirent *entry;
    DIR *dp = opendir(directory);
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;

    if (dp == NULL) {
        perror("Could not open directory");
        return;
    }

    while ((entry = readdir(dp))) {
        if (entry->d_type == DT_REG) { // Regular file
            if (thread_count < MAX_THREADS) {
                char file_path[MAX_PATH];
                snprintf(file_path, sizeof(file_path), "%s/%s", directory, entry->d_name);
                ScanParams *scan_params = malloc(sizeof(ScanParams));
                scan_params->path = strdup(file_path);
                scan_params->signatures = signatures;
                pthread_create(&threads[thread_count++], NULL, scan_file, scan_params);
            } else {
                printf("Max thread limit reached, waiting for completion...\n");
                for (int i = 0; i < thread_count; i++) {
                    pthread_join(threads[i], NULL);
                }
                thread_count = 0; // Reset thread count after joining
            }
        }
    }

    // Wait for any remaining threads to complete
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    closedir(dp);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <directory> <signature_file>\n", argv[0]);
        return 1;
    }

    VirusSignatures virus_signatures;
    load_signatures(argv[2], &virus_signatures);

    scan_directory(argv[1], &virus_signatures);

    printf("Scan complete.\n");
    return 0;
}