//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 10
#define MAX_TAG_LENGTH 32

typedef struct {
    char name[MAX_TAG_LENGTH];
    char value[MAX_LINE_LENGTH];
} Tag;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_tags = 0;
    Tag tags[MAX_NUM_TAGS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (num_tags >= MAX_NUM_TAGS) {
            printf("Maximum number of tags reached.\n");
            break;
        }

        token = strtok(line, ": ");
        if (token == NULL) {
            continue;
        }

        strcpy(tags[num_tags].name, token);
        token = strtok(NULL, ": ");
        if (token == NULL) {
            continue;
        }

        strcpy(tags[num_tags].value, token);
        num_tags++;
    }

    fclose(fp);

    printf("File: %s\n", argv[1]);
    for (int i = 0; i < num_tags; i++) {
        printf("Tag %d:\n", i + 1);
        printf("Name: %s\n", tags[i].name);
        printf("Value: %s\n", tags[i].value);
        printf("\n");
    }

    return 0;
}