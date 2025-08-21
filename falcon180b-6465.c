//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 10

typedef struct {
    char *name;
    int count;
} Tag;

void process_line(char *line, Tag tags[MAX_NUM_TAGS]) {
    char *token;
    int i;

    token = strtok(line, " ");
    while (token!= NULL) {
        for (i = 0; i < MAX_NUM_TAGS; i++) {
            if (strcmp(token, tags[i].name) == 0) {
                tags[i].count++;
                break;
            }
        }
        if (i == MAX_NUM_TAGS) {
            printf("Unknown tag: %s\n", token);
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Tag tags[MAX_NUM_TAGS] = {{"404", 0}, {"500", 0}, {"200", 0}};

    fp = fopen("access.log", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        process_line(line, tags);
    }

    fclose(fp);

    printf("Tag\tCount\n");
    for (int i = 0; i < MAX_NUM_TAGS; i++) {
        printf("%s\t%d\n", tags[i].name, tags[i].count);
    }

    return 0;
}