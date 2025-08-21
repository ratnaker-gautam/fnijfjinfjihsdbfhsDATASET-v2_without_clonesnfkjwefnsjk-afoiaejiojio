//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct {
    char *name;
    uint32_t size;
    uint32_t offset;
    char *signature;
} signature_t;

#define MAX_SIGNATURES 1024

static signature_t signatures[MAX_SIGNATURES];
static int num_signatures = 0;

static void load_signatures(const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) {
        perror("fopen");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char *name = strtok(line, ",");
        char *size = strtok(NULL, ",");
        char *offset = strtok(NULL, ",");
        char *signature = strtok(NULL, "\n");

        if (!name || !size || !offset || !signature) {
            continue;
        }

        signatures[num_signatures].name = strdup(name);
        signatures[num_signatures].size = atoi(size);
        signatures[num_signatures].offset = atoi(offset);
        signatures[num_signatures].signature = strdup(signature);
        num_signatures++;
    }

    fclose(file);
}

static int scan_file(const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) {
        perror("fopen");
        return -1;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    if (size < 0) {
        perror("ftell");
        fclose(file);
        return -1;
    }

    fseek(file, 0, SEEK_SET);

    void *buffer = malloc(size);
    if (!buffer) {
        perror("malloc");
        fclose(file);
        return -1;
    }

    fread(buffer, size, 1, file);
    fclose(file);

    for (int i = 0; i < num_signatures; i++) {
        if (size >= signatures[i].size &&
            !memcmp(buffer + signatures[i].offset, signatures[i].signature, signatures[i].size)) {
            printf("File '%s' is infected with '%s'.\n", path, signatures[i].name);
            free(buffer);
            return 1;
        }
    }

    free(buffer);
    return 0;
}

static void scan_directory(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir))) {
        char *fullpath = malloc(strlen(path) + strlen(entry->d_name) + 2);
        sprintf(fullpath, "%s/%s", path, entry->d_name);

        struct stat st;
        if (stat(fullpath, &st) < 0) {
            perror("stat");
            free(fullpath);
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            if (strcmp(entry->d_name, ".") && strcmp(entry->d_name, "..")) {
                scan_directory(fullpath);
            }
        } else {
            scan_file(fullpath);
        }

        free(fullpath);
    }

    closedir(dir);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <signatures> <target>\n", argv[0]);
        return 1;
    }

    load_signatures(argv[1]);
    scan_directory(argv[2]);

    return 0;
}