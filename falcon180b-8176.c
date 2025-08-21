//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_TAGS 10

typedef struct {
    char *key;
    char *value;
} Tag;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int num_tags = 0;
    Tag tags[MAX_NUM_TAGS];

    if (argc!= 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_tags >= MAX_NUM_TAGS) {
            printf("Maximum number of tags reached.\n");
            break;
        }

        char *key = strtok(line, ":");
        char *value = strtok(NULL, ":");

        if (key == NULL || value == NULL) {
            continue;
        }

        tags[num_tags].key = strdup(key);
        tags[num_tags].value = strdup(value);
        num_tags++;
    }

    fclose(file);

    for (int i = 0; i < num_tags; i++) {
        printf("%s: %s\n", tags[i].key, tags[i].value);
    }

    for (int i = 0; i < num_tags; i++) {
        free(tags[i].key);
        free(tags[i].value);
    }

    return 0;
}