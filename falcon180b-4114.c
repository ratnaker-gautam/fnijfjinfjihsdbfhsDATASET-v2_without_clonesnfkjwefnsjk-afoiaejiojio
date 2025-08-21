//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to scan
#define MAX_VIRUS_NAME_SIZE 50 // Maximum virus name size
#define MAX_VIRUS_SIGNATURE_SIZE 100 // Maximum virus signature size

typedef struct {
    char name[MAX_VIRUS_NAME_SIZE];
    char signature[MAX_VIRUS_SIGNATURE_SIZE];
} virus_t;

virus_t viruses[10] = {
    {"WannaCry", "EIIQZ2"},
    {"Locky", "CXEBE"},
    {"Petya", "DDE"},
    {"NotPetya", "CVE-2017-0144"},
    {"BadRabbit", "CVE-2017-8759"},
    {"Emotet", "CVE-2017-11882"},
    {"GandCrab", "CVE-2018-0802"},
    {"Ryuk", "CVE-2019-10149"},
    {"TrickBot", "CVE-2019-13647"},
    {"REvil", "CVE-2021-30116"}
};

int num_viruses = sizeof(viruses) / sizeof(viruses[0]);

int is_file_infected(char *filename) {
    FILE *fp;
    char buffer[MAX_FILE_SIZE];
    int i, j, k;

    fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("%s: Cannot open file.\n", filename);
        return 0;
    }

    for (i = 0; i < num_viruses; i++) {
        for (j = 0; j < MAX_VIRUS_SIGNATURE_SIZE; j++) {
            if (viruses[i].signature[j] == '?') {
                for (k = 0; k < MAX_VIRUS_SIGNATURE_SIZE; k++) {
                    if (viruses[i].signature[k] == '?') {
                        continue;
                    } else {
                        viruses[i].signature[j] = tolower(viruses[i].signature[k]);
                    }
                }
            }
        }
    }

    while (fread(buffer, 1, MAX_FILE_SIZE, fp) > 0) {
        for (i = 0; i < num_viruses; i++) {
            if (strstr(buffer, viruses[i].signature)!= NULL) {
                printf("%s: %s virus detected.\n", filename, viruses[i].name);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        is_file_infected(argv[i]);
    }

    return 0;
}