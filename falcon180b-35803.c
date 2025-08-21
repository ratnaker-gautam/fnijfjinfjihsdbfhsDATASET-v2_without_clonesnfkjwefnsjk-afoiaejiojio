//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUS_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char virusName[MAX_VIRUS_LENGTH];
    char fileName[MAX_FILE_NAME_LENGTH];
    int lineNumber;
} Virus;

int numViruses = 0;
Virus viruses[100];

void addVirus(char* virusName, char* fileName, int lineNumber) {
    if (numViruses >= 100) {
        printf("Error: Too many viruses found.\n");
        return;
    }
    strcpy(viruses[numViruses].virusName, virusName);
    strcpy(viruses[numViruses].fileName, fileName);
    viruses[numViruses].lineNumber = lineNumber;
    numViruses++;
}

void printViruses() {
    printf("Found %d viruses:\n", numViruses);
    for (int i = 0; i < numViruses; i++) {
        printf("%s\n", viruses[i].virusName);
    }
}

int isVirus(char* virusName, char* line) {
    int virusLength = strlen(virusName);
    int lineLength = strlen(line);
    if (lineLength < virusLength) {
        return 0;
    }
    for (int i = 0; i < virusLength; i++) {
        if (tolower(line[i])!= tolower(virusName[i])) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char line[MAX_VIRUS_LENGTH];
    while (fgets(line, MAX_VIRUS_LENGTH, file)!= NULL) {
        int lineNumber = 1;
        char* virusName = "virus";
        while (isVirus(virusName, line)) {
            addVirus(virusName, argv[1], lineNumber);
            virusName = "";
            lineNumber++;
        }
    }
    fclose(file);
    printViruses();
    return 0;
}