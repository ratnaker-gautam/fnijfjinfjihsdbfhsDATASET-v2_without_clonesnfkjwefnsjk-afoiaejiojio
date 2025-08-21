//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_IDENTIFIER_LENGTH 64
#define MAX_NUM_METADATA 128

typedef struct {
    char name[MAX_IDENTIFIER_LENGTH];
    char value[MAX_LINE_LENGTH];
} metadata;

metadata metadata_list[MAX_NUM_METADATA];
int num_metadata = 0;

void process_line(char *line) {
    char key[MAX_IDENTIFIER_LENGTH], value[MAX_LINE_LENGTH];
    char *token = strtok(line, "=");
    int i;

    if (token != NULL) {
        strcpy(key, token);
        token = strtok(NULL, "\n");

        if (token != NULL) {
            strcpy(value, token);
            for (i = 0; i < num_metadata; i++) {
                if (strcmp(metadata_list[i].name, key) == 0) {
                    strcpy(metadata_list[i].value, value);
                    return;
                }
            }
            strcpy(metadata_list[num_metadata].name, key);
            strcpy(metadata_list[num_metadata].value, value);
            num_metadata++;
        }
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        process_line(line);
    }

    fclose(fp);

    printf("\nExtracted Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("%s = %s\n", metadata_list[i].name, metadata_list[i].value);
    }

    return 0;
}