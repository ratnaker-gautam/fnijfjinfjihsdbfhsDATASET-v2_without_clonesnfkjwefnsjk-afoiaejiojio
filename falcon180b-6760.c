//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUS_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char *name;
    char *signature;
} virus_t;

virus_t viruses[] = {
    {"MyDoom", "bj`w`\x8b\x36\x6c\x6c\x20\x8b\x36"},
    {"I Love You", "f0v9fj`w`\x8b\x36\x6c\x6c\x20\x8b\x36"},
    {"Melissa", "bj`w`\x8b\x36\x6c\x6c\x20\x8b\x36"},
    {"Code Red", "f0v9fj`w`\x8b\x36\x6c\x6c\x20\x8b\x36"}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

void scan_file(char *file_name) {
    FILE *fp;
    char buffer[MAX_VIRUS_LENGTH];
    int i, j;

    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", file_name);
        return;
    }

    while (fread(buffer, 1, MAX_VIRUS_LENGTH, fp) > 0) {
        for (i = 0; i < num_viruses; i++) {
            for (j = 0; j < strlen(viruses[i].signature); j++) {
                if (buffer[j]!= viruses[i].signature[j]) {
                    break;
                }
            }
            if (j == strlen(viruses[i].signature)) {
                printf("Virus found: %s\n", viruses[i].name);
                fclose(fp);
                return;
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s file_name\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}