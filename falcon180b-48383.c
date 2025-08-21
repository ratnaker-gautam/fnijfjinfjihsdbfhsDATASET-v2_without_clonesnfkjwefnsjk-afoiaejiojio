//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_LENGTH 1024
#define MAX_FILE_SIZE (1024 * 1024)

typedef struct {
    char name[MAX_VIRUS_LENGTH];
    char signature[MAX_VIRUS_LENGTH];
} virus_t;

virus_t viruses[MAX_VIRUSES];
int num_viruses;

void add_virus(char* name, char* signature) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: too many viruses.\n");
        return;
    }

    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].signature, signature);

    num_viruses++;
}

int scan_file(char* filename) {
    FILE* file;
    char buffer[MAX_FILE_SIZE];
    int filesize;
    int i;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        return -1;
    }

    fseek(file, 0, SEEK_END);
    filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    while (fread(buffer, 1, filesize, file) > 0) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].name);
                return i;
            }
        }
    }

    fclose(file);
    return -1;
}

int main() {
    add_virus("T-virus", "T-VIRUS");
    add_virus("G-virus", "G-VIRUS");
    add_virus("Nemesis", "NEMESIS");

    char filename[256];
    printf("Enter filename to scan: ");
    scanf("%s", filename);

    int result = scan_file(filename);
    if (result >= 0) {
        printf("Infected with %s.\n", viruses[result].name);
    } else {
        printf("No viruses found.\n");
    }

    return 0;
}