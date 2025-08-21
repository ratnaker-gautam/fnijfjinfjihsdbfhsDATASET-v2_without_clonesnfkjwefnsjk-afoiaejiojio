//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_PATH_LEN 1024
#define SIGNATURE_FILE "viruses.sig"

typedef struct VirusSignature {
    char name[50];
    char signature[128];
} VirusSignature;

static VirusSignature* load_signatures(int* count) {
    FILE* file = fopen(SIGNATURE_FILE, "r");
    if (!file) {
        perror("Could not open signature file");
        return NULL;
    }

    *count = 0;
    VirusSignature* signatures = NULL;
    char line[128];

    while (fgets(line, sizeof(line), file)) {
        if (*count % 10 == 0) {
            signatures = realloc(signatures, ((*count) + 10) * sizeof(VirusSignature));
        }
        sscanf(line, "%49s %127s", signatures[*count].name, signatures[*count].signature);
        (*count)++;
    }

    fclose(file);
    return signatures;
}

static int check_file(const char* filepath, VirusSignature* signatures, int count) {
    FILE* file = fopen(filepath, "rb");
    if (!file) {
        perror("Could not open file");
        return 0; // Could not read the file
    }

    char buffer[1024];
    size_t bytesRead;
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < count; i++) {
            if (memmem(buffer, bytesRead, signatures[i].signature, strlen(signatures[i].signature)) != NULL) {
                fclose(file);
                return 1; // Virus found
            }
        }
    }

    fclose(file);
    return 0; // No virus found
}

static void scan_directory(const char* dirpath, VirusSignature* signatures, int count) {
    struct dirent* entry;
    DIR* dp = opendir(dirpath);

    if (!dp) {
        perror("Could not open directory");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char path[MAX_PATH_LEN];
            snprintf(path, sizeof(path), "%s/%s", dirpath, entry->d_name);

            struct stat st;
            if (stat(path, &st) == 0) {
                if (S_ISDIR(st.st_mode)) {
                    scan_directory(path, signatures, count);
                } else if (S_ISREG(st.st_mode)) {
                    if (check_file(path, signatures, count)) {
                        printf("Virus found in: %s\n", path);
                    }
                }
            }
        }
    }

    closedir(dp);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int signature_count = 0;
    VirusSignature* signatures = load_signatures(&signature_count);

    if (signatures == NULL) {
        return EXIT_FAILURE; // Failed to load signatures
    }

    printf("Loaded %d virus signatures.\n", signature_count);
    scan_directory(argv[1], signatures, signature_count);

    free(signatures);
    return EXIT_SUCCESS;
}