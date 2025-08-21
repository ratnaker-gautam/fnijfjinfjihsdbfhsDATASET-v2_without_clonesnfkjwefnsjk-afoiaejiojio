//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10MB
#define VIRUS_SIGNATURES_COUNT 3
#define VIRUS_SIGNATURE_SIZE 8

typedef struct {
    char *name;
    unsigned char signature[VIRUS_SIGNATURE_SIZE];
} virus_t;

virus_t viruses[] = {
    {"EICAR", {0x5F, 0xC3, 0xE9, 0x66, 0x81, 0xCA, 0xFE, 0xBA}},
    {"WannaCry", {0x57, 0x69, 0x6E, 0x64, 0x6F, 0x77, 0x73, 0x32}},
    {"Locky", {0xBD, 0x36, 0x7A, 0x6F, 0x6A, 0x6F, 0x6F, 0x6F}}
};

int is_virus(FILE *file, virus_t *virus) {
    unsigned char buffer[VIRUS_SIGNATURE_SIZE];
    int i;

    rewind(file);
    fread(buffer, 1, VIRUS_SIGNATURE_SIZE, file);

    for (i = 0; i < VIRUS_SIGNATURE_SIZE; i++) {
        if (tolower(buffer[i])!= tolower(virus->signature[i])) {
            return 0;
        }
    }

    return 1;
}

int scan_file(char *filename) {
    FILE *file;
    virus_t *virus;
    int i, is_infected = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return 1;
    }

    for (i = 0; i < VIRUS_SIGNATURES_COUNT; i++) {
        virus = &viruses[i];
        if (is_virus(file, virus)) {
            printf("Virus found: %s\n", virus->name);
            is_infected = 1;
            break;
        }
    }

    fclose(file);

    if (!is_infected) {
        printf("File is clean.\n");
    }

    return 0;
}

int main(int argc, char *argv[]) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        scan_file(argv[i]);
    }

    return 0;
}