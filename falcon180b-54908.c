//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_VIRUS_COUNT 100

typedef struct {
    char *name;
    char *signature;
} Virus;

Virus viruses[MAX_VIRUS_COUNT];
int virus_count = 0;

void add_virus(char *name, char *signature) {
    if (virus_count >= MAX_VIRUS_COUNT) {
        printf("Error: Maximum virus count reached.\n");
        return;
    }

    viruses[virus_count].name = strdup(name);
    viruses[virus_count].signature = strdup(signature);

    virus_count++;
}

bool scan_file(char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file '%s'.\n", filename);
        return false;
    }

    char buffer[4096];
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < virus_count; i++) {
            char *signature = viruses[i].signature;
            char *data = buffer;

            while (*data!= '\0' && *signature!= '\0') {
                if (tolower(*data)!= tolower(*signature)) {
                    signature++;
                    data--;
                    continue;
                }

                signature++;
                data++;
            }

            if (*signature == '\0') {
                printf("Virus found: %s\n", viruses[i].name);
                return true;
            }
        }
    }

    fclose(file);
    return false;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    scan_file(filename);

    return 0;
}