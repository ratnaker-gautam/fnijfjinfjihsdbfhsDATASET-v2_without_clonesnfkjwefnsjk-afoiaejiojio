//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_SIZE 1000

struct virus {
    char name[100];
    char signature[MAX_VIRUS_SIZE];
};

void load_database(struct virus viruses[]) {
    FILE *fp;
    char line[1000];
    int count = 0;

    fp = fopen("database.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open database file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_VIRUSES) {
            printf("Error: Database is full.\n");
            exit(1);
        }

        strcpy(viruses[count].name, line);
        fgets(viruses[count].signature, MAX_VIRUS_SIZE, fp);

        count++;
    }

    fclose(fp);
}

void scan_file(struct virus viruses[], char *filename) {
    FILE *fp;
    char line[1000];
    int i, j;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        for (i = 0; i < MAX_VIRUSES; i++) {
            for (j = 0; j < strlen(viruses[i].signature); j++) {
                if (line[j]!= viruses[i].signature[j]) {
                    break;
                }

                if (j == strlen(viruses[i].signature) - 1) {
                    printf("Virus detected: %s\n", viruses[i].name);
                    return;
                }
            }
        }
    }

    printf("No viruses found.\n");
}

int main() {
    struct virus viruses[MAX_VIRUSES];

    load_database(viruses);

    char filename[100];

    printf("Enter filename to scan: ");
    scanf("%s", filename);

    scan_file(viruses, filename);

    return 0;
}