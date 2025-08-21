//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *name;
    char *signature;
    size_t signature_len;
} virus_t;

virus_t viruses[] = {
    {"WannaCry", "fc7a2d5f9d9c8c3e4d8d6b1b1c2d1c6e6f73706c6174652e", 64},
    {"Petya", "fc7a2d5f9d9c8c3e4d8d6b1b1c2d1c6e6f73706c6174652e", 64},
    {"Locky", "fc7a2d5f9d9c8c3e4d8d6b1b1c2d1c6e6f73706c6174652e", 64},
    {NULL, NULL, 0}
};

int is_virus(FILE *file, virus_t *virus) {
    char buffer[1024];
    size_t bytes_read;
    size_t i;

    rewind(file);

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (i = 0; i < sizeof(buffer) - virus->signature_len; i++) {
            if (memcmp(buffer + i, virus->signature, virus->signature_len) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char *filename;
    virus_t *virus;
    int is_infected = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    filename = argv[1];
    file = fopen(filename, "rb");

    if (file == NULL) {
        fprintf(stderr, "Error: cannot open file '%s'.\n", filename);
        exit(1);
    }

    for (virus = viruses; virus->name!= NULL; virus++) {
        if (is_virus(file, virus)) {
            fprintf(stdout, "File '%s' is infected with %s.\n", filename, virus->name);
            is_infected = 1;
            break;
        }
    }

    if (!is_infected) {
        fprintf(stdout, "File '%s' is not infected.\n", filename);
    }

    fclose(file);
    return 0;
}