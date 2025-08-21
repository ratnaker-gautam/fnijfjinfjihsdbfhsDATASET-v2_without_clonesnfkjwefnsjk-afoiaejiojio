//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIG 100
#define MAX_FILE 1000

typedef struct {
    char *name;
    char *signature;
    int len;
} Signature;

Signature signatures[MAX_SIG];
int num_sigs = 0;

int load_signatures(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return -1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *name = strtok(line, ":");
        char *signature = strtok(NULL, ":");
        if (name && signature) {
            signatures[num_sigs].name = strdup(name);
            signatures[num_sigs].signature = strdup(signature);
            signatures[num_sigs].len = strlen(signature);
            num_sigs++;
        }
    }

    fclose(fp);

    return 0;
}

int scan_file(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    rewind(fp);

    char *buffer = malloc(size);
    fread(buffer, size, 1, fp);

    int found = 0;
    for (int i = 0; i < num_sigs; i++) {
        char *ptr = buffer;
        while (ptr = memmem(ptr, size - (ptr - buffer), signatures[i].signature, signatures[i].len)) {
            printf("Found %s at offset %ld\n", signatures[i].name, ptr - buffer);
            found = 1;
            break;
        }
    }

    free(buffer);
    fclose(fp);

    return found;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <signatures file> <file to scan>\n", argv[0]);
        return 1;
    }

    if (load_signatures(argv[1]) == -1) {
        printf("Error loading signatures file\n");
        return 1;
    }

    if (scan_file(argv[2]) == -1) {
        printf("Error scanning file\n");
        return 1;
    }

    return 0;
}