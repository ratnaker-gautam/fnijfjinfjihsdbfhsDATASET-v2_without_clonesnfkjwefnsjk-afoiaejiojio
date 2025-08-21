//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 10
#define MAX_VIRUS_NAME_LEN 100
#define MAX_FILE_NAME_LEN 1000

typedef struct {
    char name[MAX_VIRUS_NAME_LEN];
    char signature[MAX_FILE_NAME_LEN];
} virus_t;

void load_viruses(virus_t viruses[MAX_VIRUSES]) {
    int i = 0;
    virus_t virus;

    while (i < MAX_VIRUSES && scanf("Enter virus name: %s\nEnter virus signature: ", virus.name, virus.signature) == 2) {
        viruses[i++] = virus;
    }
}

int scan_file(const char* file_name, virus_t viruses[MAX_VIRUSES]) {
    FILE* file = fopen(file_name, "rb");
    if (!file) {
        printf("Error: Could not open file %s\n", file_name);
        return -1;
    }

    char buffer[4096];
    int file_size = 0;
    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        file_size += sizeof(buffer);
    }
    fclose(file);

    int i;
    for (i = 0; i < MAX_VIRUSES; i++) {
        if (strstr(buffer, viruses[i].signature)) {
            printf("Virus found: %s\n", viruses[i].name);
            return 1;
        }
    }

    return 0;
}

int main() {
    virus_t viruses[MAX_VIRUSES];
    load_viruses(viruses);

    char file_name[MAX_FILE_NAME_LEN];
    while (1) {
        printf("Enter file name to scan: ");
        scanf("%s", file_name);
        int result = scan_file(file_name, viruses);
        if (result == -1) {
            continue;
        } else if (result == 1) {
            break;
        }
    }

    return 0;
}