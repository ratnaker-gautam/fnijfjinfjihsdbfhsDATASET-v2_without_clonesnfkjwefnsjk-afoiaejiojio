//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *name;
    char *value;
} Metadata;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    Metadata *metadata_list = NULL;
    int metadata_count = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (strncmp(token, "title:", 6) == 0) {
                metadata_list = realloc(metadata_list, sizeof(Metadata) * ++metadata_count);
                metadata_list[metadata_count - 1].name = strdup("title");
                metadata_list[metadata_count - 1].value = strdup(token + 6);
            } else if (strncmp(token, "author:", 7) == 0) {
                metadata_list = realloc(metadata_list, sizeof(Metadata) * ++metadata_count);
                metadata_list[metadata_count - 1].name = strdup("author");
                metadata_list[metadata_count - 1].value = strdup(token + 7);
            } else if (strncmp(token, "date:", 5) == 0) {
                metadata_list = realloc(metadata_list, sizeof(Metadata) * ++metadata_count);
                metadata_list[metadata_count - 1].name = strdup("date");
                metadata_list[metadata_count - 1].value = strdup(token + 5);
            }
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(file);

    for (int i = 0; i < metadata_count; i++) {
        printf("Metadata %d:\n", i + 1);
        printf("Name: %s\n", metadata_list[i].name);
        printf("Value: %s\n\n", metadata_list[i].value);
    }

    free(metadata_list);

    return 0;
}