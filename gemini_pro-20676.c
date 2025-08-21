//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUS_SIGS 64
#define MAX_VIRUS_SIG_LEN 256

typedef struct _virus_sig {
    char *pattern;
    int len;
} virus_sig;

virus_sig virus_sigs[MAX_VIRUS_SIGS];
int num_virus_sigs;

void load_virus_sigs() {
    FILE *fp = fopen("virus_sigs.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Could not open virus signature file\n");
        exit(1);
    }

    char line[MAX_VIRUS_SIG_LEN];
    while (fgets(line, MAX_VIRUS_SIG_LEN, fp) != NULL) {
        if (strlen(line) == 0 || line[0] == '\n') {
            continue;
        }

        virus_sigs[num_virus_sigs].pattern = strdup(line);
        virus_sigs[num_virus_sigs].len = strlen(line) - 1;
        num_virus_sigs++;
    }

    fclose(fp);
}

int scan_file(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    long int file_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *buffer = malloc(file_size);
    if (buffer == NULL) {
        fprintf(stderr, "Could not allocate memory for file buffer\n");
        fclose(fp);
        return -1;
    }

    fread(buffer, file_size, 1, fp);
    fclose(fp);

    for (int i = 0; i < num_virus_sigs; i++) {
        for (int j = 0; j < file_size - virus_sigs[i].len; j++) {
            if (memcmp(&buffer[j], virus_sigs[i].pattern, virus_sigs[i].len) == 0) {
                printf("Virus signature %s found at offset %d in file %s\n", virus_sigs[i].pattern, j, filename);
                free(buffer);
                return 1;
            }
        }
    }

    free(buffer);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ...\n", argv[0]);
        return 1;
    }

    load_virus_sigs();

    for (int i = 1; i < argc; i++) {
        if (scan_file(argv[i]) == 1) {
            return 1;
        }
    }

    printf("No viruses found\n");
    return 0;
}