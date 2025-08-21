//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_VIRUSES 100
#define MAX_FILE_NAME 100

typedef struct {
    char name[MAX_FILE_NAME];
    char signature[MAX_FILE_NAME];
} virus;

virus viruses[MAX_VIRUSES];
int num_viruses = 0;

void load_viruses() {
    FILE *file;
    char line[MAX_FILE_NAME];
    virus new_virus;

    file = fopen("viruses.txt", "r");
    if (file == NULL) {
        printf("Error loading viruses.\n");
        exit(1);
    }

    while (fgets(line, MAX_FILE_NAME, file)!= NULL) {
        strcpy(new_virus.name, line);
        strcpy(new_virus.signature, "");
        num_viruses++;
    }

    fclose(file);
}

void scan_file(char *filename) {
    FILE *file;
    char line[MAX_FILE_NAME];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_FILE_NAME, file)!= NULL) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(line, viruses[i].signature)!= NULL) {
                printf("Virus found: %s\n", viruses[i].name);
                exit(1);
            }
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    int i;

    load_viruses();

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    scan_file(argv[1]);

    return 0;
}