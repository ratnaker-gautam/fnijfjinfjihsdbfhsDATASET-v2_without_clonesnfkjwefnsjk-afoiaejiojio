//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_VIRUS_LENGTH 256
#define MAX_VIRUSES 100

typedef struct {
    char name[MAX_VIRUS_LENGTH];
    char signature[MAX_VIRUS_LENGTH];
} Virus;

Virus viruses[MAX_VIRUSES];
int num_viruses;

bool load_viruses(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error loading viruses file: %s\n", filename);
        return false;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* name = strtok(line, ":");
        char* signature = strtok(NULL, ":");

        if (name == NULL || signature == NULL) {
            printf("Invalid virus definition: %s\n", line);
            continue;
        }

        strcpy(viruses[num_viruses].name, name);
        strcpy(viruses[num_viruses].signature, signature);
        num_viruses++;
    }

    fclose(fp);
    return true;
}

bool scan_file(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        return false;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        int i;
        for (i = 0; i < num_viruses; i++) {
            if (strstr(line, viruses[i].signature)!= NULL) {
                printf("Virus found in file: %s\n", viruses[i].name);
                return true;
            }
        }
    }

    fclose(fp);
    return false;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <viruses_file> <file_to_scan>\n", argv[0]);
        return 1;
    }

    load_viruses(argv[1]);

    if (scan_file(argv[2])) {
        return 1;
    }

    return 0;
}