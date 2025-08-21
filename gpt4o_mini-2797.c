//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LENGTH 512
#define MAX_SIG_LENGTH 64
#define MAX_SIG_COUNT 100

typedef struct {
    char signature[MAX_SIG_LENGTH];
    char description[MAX_SIG_LENGTH];
} VirusSignature;

typedef struct {
    VirusSignature signatures[MAX_SIG_COUNT];
    int count;
} VirusDatabase;

void initializeVirusDatabase(VirusDatabase *db) {
    db->count = 0;
    
    // Example hardcoded virus signatures
    strcpy(db->signatures[db->count].signature, "EICAR-Test-File");
    strcpy(db->signatures[db->count].description, "EICAR Test Virus");
    db->count++;

    strcpy(db->signatures[db->count].signature, "malware-sample");
    strcpy(db->signatures[db->count].description, "Example Malware");
    db->count++;
}

int scanFile(const char *filePath, const VirusDatabase *db) {
    FILE *file = fopen(filePath, "r");
    char buffer[1024];
    int found = 0;

    if (!file) {
        perror("Error opening file");
        return 0;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        for (int i = 0; i < db->count; i++) {
            if (strstr(buffer, db->signatures[i].signature) != NULL) {
                printf("Virus found in file %s: %s\n", filePath, db->signatures[i].description);
                found = 1;
            }
        }
    }

    fclose(file);
    return found;
}

void scanDirectory(const char *dirPath, const VirusDatabase *db) {
    struct dirent *entry;
    DIR *dp = opendir(dirPath);
    char fullPath[MAX_PATH_LENGTH];

    if (dp == NULL) {
        perror("Error opening directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_type == DT_DIR) {
            if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
                snprintf(fullPath, sizeof(fullPath), "%s/%s", dirPath, entry->d_name);
                scanDirectory(fullPath, db);
            }
        } else {
            snprintf(fullPath, sizeof(fullPath), "%s/%s", dirPath, entry->d_name);
            scanFile(fullPath, db);
        }
    }

    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_to_scan>\n", argv[0]);
        return EXIT_FAILURE;
    }

    VirusDatabase db;
    initializeVirusDatabase(&db);

    printf("Starting scan in directory: %s\n", argv[1]);
    
    scanDirectory(argv[1], &db);
    
    printf("Scan completed.\n");
    return EXIT_SUCCESS;
}