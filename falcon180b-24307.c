//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 10
#define MAX_VIRUS_NAME_LENGTH 100
#define MAX_VIRUS_SIGNATURE_LENGTH 1000

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    char signature[MAX_VIRUS_SIGNATURE_LENGTH];
} virus_t;

void scan_file(FILE *file, virus_t viruses[], int num_viruses) {
    char buffer[1024];
    int buffer_size = fread(buffer, 1, sizeof(buffer), file);

    for (int i = 0; i < num_viruses; i++) {
        int signature_size = strlen(viruses[i].signature);
        int j = 0;

        while (j < buffer_size - signature_size) {
            if (memcmp(buffer + j, viruses[i].signature, signature_size) == 0) {
                printf("Virus found: %s\n", viruses[i].name);
                exit(1);
            }
            j++;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    virus_t viruses[MAX_VIRUSES] = {
        {"WannaCry", "FCKZ*EAAAEA"},
        {"Locky", "7zXtPpA*EAAQBA"},
        {"Cryptolocker", "FCKZ*EAAAEA"}
    };

    int num_viruses = sizeof(viruses) / sizeof(virus_t);

    scan_file(file, viruses, num_viruses);

    fclose(file);
    return 0;
}