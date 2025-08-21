//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_METADATA_COUNT 100

typedef struct {
    char *key;
    char *value;
} Metadata;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *word;
    Metadata metadata[MAX_METADATA_COUNT];
    int count = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (strcasecmp(word, "title") == 0) {
                metadata[count].key = strdup("title");
                metadata[count].value = strdup(word + strlen("title:") + 1);
                count++;
            } else if (strcasecmp(word, "author") == 0) {
                metadata[count].key = strdup("author");
                metadata[count].value = strdup(word + strlen("author:") + 1);
                count++;
            } else if (strcasecmp(word, "date") == 0) {
                metadata[count].key = strdup("date");
                metadata[count].value = strdup(word + strlen("date:") + 1);
                count++;
            } else if (strcasecmp(word, "description") == 0) {
                metadata[count].key = strdup("description");
                metadata[count].value = strdup(word + strlen("description:") + 1);
                count++;
            } else if (strcasecmp(word, "keywords") == 0) {
                metadata[count].key = strdup("keywords");
                metadata[count].value = strdup(word + strlen("keywords:") + 1);
                count++;
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Metadata:\n");
    for (int i = 0; i < count; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}