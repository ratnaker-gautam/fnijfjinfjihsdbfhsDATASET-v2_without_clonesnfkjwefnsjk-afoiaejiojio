//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define SIGNATURE_SIZE 4

typedef struct {
    char *name;
    uint32_t signature;
} virus_t;

virus_t viruses[] = {
    { "EICAR", 0x41414141 },
    { "Melissa", 0x464d444d },
    { "ILOVEYOU", 0x41434f52 },
    { "MyDoom", 0x444f4f4d }
};

int scan_file(FILE *f, virus_t *viruses, size_t n) {
    uint32_t buffer[SIGNATURE_SIZE];
    size_t read;

    while ((read = fread(buffer, sizeof(uint32_t), SIGNATURE_SIZE, f)) == SIGNATURE_SIZE) {
        for (size_t i = 0; i < n; i++) {
            if (buffer[0] == viruses[i].signature) {
                return 1;
            }
        }
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    int infected = scan_file(f, viruses, sizeof(viruses) / sizeof(virus_t));
    fclose(f);

    if (infected) {
        printf("File %s is infected!\n", argv[1]);
    } else {
        printf("File %s is clean.\n", argv[1]);
    }

    return 0;
}