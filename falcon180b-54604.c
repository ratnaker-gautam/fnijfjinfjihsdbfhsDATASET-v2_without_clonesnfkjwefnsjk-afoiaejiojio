//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VIRUSES 100
#define MAX_VIRUS_NAME_LENGTH 50
#define MAX_FILE_NAME_LENGTH 256
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    char signature[MAX_LINE_LENGTH];
} virus;

virus viruses[MAX_VIRUSES];
int num_viruses;

char *read_file(char *filename) {
    FILE *fp;
    char *buffer = NULL;
    size_t len = 0;
    ssize_t read;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    while ((read = getline(&buffer, &len, fp))!= -1) {
        if (read > 0) {
            buffer[read - 1] = '\0';
        }
    }

    fclose(fp);
    return buffer;
}

void add_virus(char *name, char *signature) {
    if (num_viruses >= MAX_VIRUSES) {
        printf("Error: Maximum number of viruses reached.\n");
        return;
    }

    strcpy(viruses[num_viruses].name, name);
    strcpy(viruses[num_viruses].signature, signature);
    num_viruses++;
}

int scan_file(char *filename) {
    char *buffer;
    char *line;
    int found = 0;

    buffer = read_file(filename);
    if (buffer == NULL) {
        return -1;
    }

    line = strtok(buffer, "\n");
    while (line!= NULL) {
        int i;
        for (i = 0; i < num_viruses; i++) {
            if (strstr(line, viruses[i].signature)!= NULL) {
                printf("Virus found in file: %s\n", filename);
                printf("Signature: %s\n", viruses[i].signature);
                found = 1;
                break;
            }
        }
        line = strtok(NULL, "\n");
    }

    free(buffer);
    return found;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    add_virus("EICAR", "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*");
    add_virus("Worm", "This program cannot be run in DOS mode.");

    int result = scan_file(argv[1]);
    if (result == -1) {
        printf("Error reading file.\n");
    } else if (result == 0) {
        printf("No viruses found.\n");
    }

    return 0;
}