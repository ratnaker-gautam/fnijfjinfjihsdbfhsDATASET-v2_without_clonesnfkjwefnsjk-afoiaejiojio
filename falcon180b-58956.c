//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_LENGTH 100

typedef struct {
    char name[MAX_VIRUS_LENGTH];
    char signature[MAX_VIRUS_LENGTH];
} Virus;

int numViruses = 0;
Virus viruses[MAX_VIRUSES];

void addVirus(char* name, char* signature) {
    if (numViruses >= MAX_VIRUSES) {
        printf("Error: Too many viruses\n");
        return;
    }

    strcpy(viruses[numViruses].name, name);
    strcpy(viruses[numViruses].signature, signature);

    numViruses++;
}

int scanFile(FILE* file) {
    char line[1024];
    int lineNumber = 1;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char* token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            for (int i = 0; i < numViruses; i++) {
                if (strstr(token, viruses[i].signature)!= NULL) {
                    printf("Virus found on line %d: %s\n", lineNumber, viruses[i].name);
                    return 1;
                }
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
        lineNumber++;
    }

    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    int result = scanFile(file);

    fclose(file);

    return result;
}