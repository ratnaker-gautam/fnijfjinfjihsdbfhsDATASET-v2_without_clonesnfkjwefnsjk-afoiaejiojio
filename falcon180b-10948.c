//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUS_SIZE 1024
#define VIRUS_FOUND 1
#define NO_VIRUS 0

typedef struct {
    char name[32];
    unsigned char signature[MAX_VIRUS_SIZE];
    unsigned int size;
} virus_t;

virus_t viruses[] = {
    {"Dummy", "\x41\x42\x43\x44\x45\x46\x47\x48", 8},
    {"Happy", "\x49\x4A\x4B\x4C\x4D\x4E\x4F\x50", 8},
    {"Cheerful", "\x51\x52\x53\x54\x55\x56\x57\x58", 8}
};

int num_viruses = sizeof(viruses) / sizeof(virus_t);

void scan_file(FILE *file, virus_t *virus) {
    unsigned char buffer[MAX_VIRUS_SIZE];
    unsigned int i, j, found = 0;

    rewind(file);

    while (!feof(file)) {
        fread(buffer, 1, MAX_VIRUS_SIZE, file);
        for (i = 0; i < virus->size &&!found; i++) {
            for (j = 0; j < MAX_VIRUS_SIZE - virus->size + i; j++) {
                if (buffer[j]!= virus->signature[i]) {
                    break;
                }
            }
            if (j == virus->size) {
                found = 1;
                break;
            }
        }
    }

    if (found) {
        printf("Virus '%s' found in file!\n", virus->name);
    } else {
        printf("No virus found in file.\n");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    int i;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return NO_VIRUS;
    }

    file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return NO_VIRUS;
    }

    for (i = 0; i < num_viruses; i++) {
        scan_file(file, &viruses[i]);
    }

    fclose(file);
    return VIRUS_FOUND;
}