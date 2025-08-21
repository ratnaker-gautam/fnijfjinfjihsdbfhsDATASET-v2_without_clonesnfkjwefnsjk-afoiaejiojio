//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 10

typedef struct {
    char *name;
    char *value;
} Tag;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int num_tags = 0;
    Tag tags[MAX_NUM_TAGS];

    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read in metadata tags
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (num_tags >= MAX_NUM_TAGS) {
            printf("Error: Too many metadata tags\n");
            exit(1);
        }
        char *name_start = strstr(line, "Name: ");
        if (name_start!= NULL) {
            char *name_end = strchr(name_start, '\n');
            *name_end = '\0';
            tags[num_tags].name = strdup(name_start + strlen("Name: "));
            num_tags++;
        }
        char *value_start = strstr(line, "Value: ");
        if (value_start!= NULL) {
            char *value_end = strchr(value_start, '\n');
            *value_end = '\0';
            tags[num_tags - 1].value = strdup(value_start + strlen("Value: "));
        }
    }

    // Print out metadata tags
    for (int i = 0; i < num_tags; i++) {
        printf("Name: %s\nValue: %s\n", tags[i].name, tags[i].value);
    }

    fclose(fp);
    return 0;
}