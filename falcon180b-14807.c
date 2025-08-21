//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024

typedef struct {
    char *signature;
    int size;
    int offset;
} Signature;

Signature virus_signatures[] = {
    {"EICAR-Test-File", 68, 0},
    {"W32.Stration", 32, 0},
    {"MyDoom", 32, 0},
    {"I Love You", 32, 0},
    {"Melissa", 32, 0},
    {"Slammer", 32, 0}
};

int num_signatures = sizeof(virus_signatures) / sizeof(Signature);

void scan_file(FILE *fp, char *filename) {
    char buffer[MAX_SIZE];
    int i, j, k, match = 0;

    while ((i = fread(buffer, 1, MAX_SIZE, fp)) > 0) {
        for (j = 0; j < num_signatures; j++) {
            for (k = 0; k < virus_signatures[j].size; k++) {
                if (tolower(buffer[k])!= tolower(virus_signatures[j].signature[k])) {
                    break;
                }
            }
            if (k == virus_signatures[j].size) {
                match = 1;
                printf("%s: %s detected at offset %d\n", filename, virus_signatures[j].signature, virus_signatures[j].offset + k);
            }
        }
        if (!match) {
            printf("%s: No viruses detected\n", filename);
            match = 0;
        }
    }

    if (ferror(fp)) {
        printf("Error reading file %s\n", filename);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    scan_file(fp, argv[1]);

    fclose(fp);

    return 0;
}