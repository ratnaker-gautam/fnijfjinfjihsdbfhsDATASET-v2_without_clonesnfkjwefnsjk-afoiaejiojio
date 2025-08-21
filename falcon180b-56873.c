//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUS_LENGTH 100
#define MAX_FILE_NAME_LENGTH 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char virusName[MAX_VIRUS_LENGTH];
    char signature[MAX_VIRUS_LENGTH];
} Virus;

Virus viruses[] = {
    {
       .virusName = "Trojan",
       .signature = "eTrojan"
    },
    {
       .virusName = "Worm",
       .signature = "eWorm"
    },
    {
       .virusName = "Virus",
       .signature = "eVirus"
    }
};

int virusCount = sizeof(viruses) / sizeof(Virus);

void scanFile(FILE *file, Virus *viruses, int virusCount) {
    char line[MAX_LINE_LENGTH];
    char fileName[MAX_FILE_NAME_LENGTH];
    int lineNumber = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lineNumber++;

        // Check for virus signature in line
        for (int i = 0; i < virusCount; i++) {
            int virusLength = strlen(viruses[i].signature);
            if (strstr(line, viruses[i].signature)!= NULL) {
                printf("Virus found in line %d: %s\n", lineNumber, viruses[i].virusName);
                exit(1);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    scanFile(file, viruses, virusCount);

    fclose(file);
    exit(0);
}