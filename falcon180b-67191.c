//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_LENGTH 100

typedef struct {
    char name[MAX_VIRUS_LENGTH];
    char signature[MAX_VIRUS_LENGTH];
} virus;

virus viruses[MAX_VIRUSES];
int num_viruses;

void load_viruses() {
    FILE *fp;
    char line[MAX_VIRUS_LENGTH];
    int i = 0;

    fp = fopen("viruses.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open viruses.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_VIRUS_LENGTH, fp)!= NULL) {
        strcpy(viruses[i].name, line);
        strcpy(viruses[i].signature, "");
        i++;
    }

    num_viruses = i;
    fclose(fp);
}

void scan_file(char *filename) {
    FILE *fp;
    char line[MAX_VIRUS_LENGTH];
    int i, j;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_VIRUS_LENGTH, fp)!= NULL) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(line, viruses[i].name)!= NULL) {
                for (j = 0; j < strlen(viruses[i].name); j++) {
                    viruses[i].signature[j] = line[j];
                }
                printf("Virus found: %s\n", viruses[i].name);
                break;
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_viruses();
    scan_file(argv[1]);

    return 0;
}