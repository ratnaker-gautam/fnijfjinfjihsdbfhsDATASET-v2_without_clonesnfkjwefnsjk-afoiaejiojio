//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 255
#define MAX_VIRUS_SIGNATURES 100
#define MAX_VIRUS_NAME_LEN 50

typedef struct {
    char virusName[MAX_VIRUS_NAME_LEN];
    char virusSignature[MAX_VIRUS_SIGNATURES][MAX_FILE_NAME_LEN];
    int numSignatures;
} VirusDefinition;

int findVirus(FILE *file, VirusDefinition virus) {
    char line[MAX_FILE_NAME_LEN];
    int found = 0;
    while (fgets(line, MAX_FILE_NAME_LEN, file)!= NULL) {
        int i;
        for (i = 0; i < virus.numSignatures; i++) {
            if (strstr(line, virus.virusSignature[i])!= NULL) {
                printf("Found virus: %s\n", virus.virusName);
                found = 1;
                break;
            }
        }
        if (found) break;
    }
    return found;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <virus_definition_file> <file_to_scan>\n", argv[0]);
        return 1;
    }

    FILE *virusDefFile = fopen(argv[1], "r");
    if (virusDefFile == NULL) {
        printf("Error opening virus definition file.\n");
        return 1;
    }

    VirusDefinition virus;
    virus.numSignatures = 0;

    char line[MAX_FILE_NAME_LEN];
    while (fgets(line, MAX_FILE_NAME_LEN, virusDefFile)!= NULL) {
        if (line[0] == '#') continue; // skip comments
        char *name = strtok(line, ":");
        char *signature = strtok(NULL, ":");
        if (name == NULL || signature == NULL) {
            printf("Error parsing virus definition.\n");
            return 1;
        }
        strcpy(virus.virusName, name);
        strcpy(virus.virusSignature[virus.numSignatures], signature);
        virus.numSignatures++;
    }

    fclose(virusDefFile);

    FILE *fileToScan = fopen(argv[2], "r");
    if (fileToScan == NULL) {
        printf("Error opening file to scan.\n");
        return 1;
    }

    int foundVirus = findVirus(fileToScan, virus);

    fclose(fileToScan);

    return foundVirus;
}