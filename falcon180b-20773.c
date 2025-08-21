//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10MB
#define MAX_LINE_LENGTH 1024
#define MAX_VIRUS_SIGNATURES 100

typedef struct {
    char *name;
    char *signature;
} VirusSignature;

VirusSignature virusSignatures[] = {
    {"Worm.Mydoom", "This is a Mydoom worm"},
    {"Backdoor.SubSeven", "This is a SubSeven backdoor"},
    {"Trojan.Agent", "This is an Agent Trojan"}
};

int numVirusSignatures = sizeof(virusSignatures) / sizeof(VirusSignature);

void scanFile(FILE *file) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int lineNumber = 1;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lineNumber++;

        token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            int i;

            for (i = 0; i < numVirusSignatures; i++) {
                if (strstr(token, virusSignatures[i].signature)!= NULL) {
                    printf("Line %d: Possible virus signature found - %s\n", lineNumber, virusSignatures[i].name);
                }
            }

            token = strtok(NULL, " \t\r\n");
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char *filename;
    int fileSize;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file '%s'\n", filename);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);

    if (fileSize > MAX_FILE_SIZE) {
        printf("File is too large (%d bytes)\n", fileSize);
        fclose(file);
        return 1;
    }

    rewind(file);
    scanFile(file);

    fclose(file);

    return 0;
}