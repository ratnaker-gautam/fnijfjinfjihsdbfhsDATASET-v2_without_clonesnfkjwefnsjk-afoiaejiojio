//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_NUM_TAGS 100

typedef struct {
    char *key;
    char *value;
} Tag;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    int num_tags = 0;
    Tag tags[MAX_NUM_TAGS];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *pos = strchr(line, ':');
        if (pos == NULL) {
            continue;
        }

        *pos = '\0';
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (num_tags >= MAX_NUM_TAGS) {
            printf("Maximum number of tags reached.\n");
            break;
        }

        tags[num_tags].key = strdup(token);
        tags[num_tags].value = strdup(pos + 1);
        num_tags++;
    }

    for (int i = 0; i < num_tags; i++) {
        printf("%s: %s\n", tags[i].key, tags[i].value);
    }

    for (int i = 0; i < num_tags; i++) {
        free(tags[i].key);
        free(tags[i].value);
    }

    fclose(fp);
    return 0;
}