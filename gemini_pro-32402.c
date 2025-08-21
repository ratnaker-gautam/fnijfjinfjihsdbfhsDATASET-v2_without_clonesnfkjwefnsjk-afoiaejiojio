//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIGS 100
#define MAX_SIZE 1024

typedef struct {
    char *sig;
    int len;
} sig_t;

sig_t sigs[MAX_SIGS];
int num_sigs;

void init_sigs() {
    // TODO: Load signatures from a file
    num_sigs = 0;
}

int scan_file(char *filename) {
    FILE *fp;
    char *buffer;
    int i;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    long fsize = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    buffer = malloc(fsize);
    if (buffer == NULL) {
        fclose(fp);
        return -1;
    }

    fread(buffer, 1, fsize, fp);
    fclose(fp);

    for (i = 0; i < num_sigs; i++) {
        if (strstr(buffer, sigs[i].sig) != NULL) {
            free(buffer);
            return 1;
        }
    }

    free(buffer);
    return 0;
}

int main(int argc, char **argv) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    init_sigs();

    for (i = 1; i < argc; i++) {
        if (scan_file(argv[i]) == 1) {
            printf("File %s is infected\n", argv[i]);
        } else {
            printf("File %s is clean\n", argv[i]);
        }
    }

    return 0;
}