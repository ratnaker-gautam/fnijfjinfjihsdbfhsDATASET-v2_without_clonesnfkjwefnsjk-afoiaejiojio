//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 1000
#define MAX_VIRUS_LENGTH 1024

typedef struct {
    char name[MAX_VIRUS_LENGTH];
    char signature[MAX_VIRUS_LENGTH];
} virus;

int virus_count = 0;
virus viruses[MAX_VIRUSES];

void add_virus(char* name, char* signature) {
    if (virus_count >= MAX_VIRUSES) {
        printf("Error: Maximum number of viruses reached.\n");
        return;
    }

    strcpy(viruses[virus_count].name, name);
    strcpy(viruses[virus_count].signature, signature);

    virus_count++;
}

int scan_file(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        return -1;
    }

    char buffer[MAX_VIRUS_LENGTH];
    int file_size = 0;
    while (fread(buffer, 1, MAX_VIRUS_LENGTH, file) > 0) {
        file_size += fread(buffer, 1, MAX_VIRUS_LENGTH, file);
        for (int i = 0; i < virus_count; i++) {
            if (strstr(buffer, viruses[i].signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].name);
                return i;
            }
        }
    }

    fclose(file);
    return -1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    add_virus("EICAR", "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*");
    add_virus("WannaCry", "fc3a6c8e8f816c4491d0a8c4c8f99741");

    int result = scan_file(argv[1]);

    if (result == -1) {
        printf("No viruses found.\n");
    }

    return 0;
}