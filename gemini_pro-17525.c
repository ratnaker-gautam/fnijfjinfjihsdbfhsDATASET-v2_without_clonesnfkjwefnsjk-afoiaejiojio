//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_SIZE 1000

typedef struct {
    char name[32];
    uint8_t signature[MAX_VIRUS_SIZE];
    size_t signature_size;
} virus_t;

static virus_t viruses[MAX_VIRUSES];
static size_t num_viruses;

static void load_viruses() {
    FILE *f = fopen("viruses.txt", "r");
    if (!f) {
        perror("fopen");
        exit(1);
    }

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '#') {
            continue;
        }

        char *name = strtok(line, ":");
        char *signature = strtok(NULL, ":");

        if (!name || !signature) {
            continue;
        }

        strcpy(viruses[num_viruses].name, name);
        int i;
        for (i = 0; i < MAX_VIRUS_SIZE; i++) {
            viruses[num_viruses].signature[i] = (uint8_t)strtol(signature + i * 2, NULL, 16);
        }
        viruses[num_viruses].signature_size = i;

        num_viruses++;
    }

    fclose(f);
}

static int scan_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        perror("fopen");
        return -1;
    }

    uint8_t buffer[MAX_VIRUS_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), f)) > 0) {
        for (size_t i = 0; i < num_viruses; i++) {
            if (memcmp(buffer, viruses[i].signature, viruses[i].signature_size) == 0) {
                printf("File %s is infected with %s\n", filename, viruses[i].name);
                return 1;
            }
        }
    }

    fclose(f);

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    load_viruses();

    return scan_file(argv[1]);
}