//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

struct Metadata {
    char *title;
    char *author;
    char *date;
    char *description;
};

struct Metadata *extract_metadata(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    struct Metadata *metadata = malloc(sizeof(struct Metadata));

    while (fgets(line, 1024, fp) != NULL) {
        if (strstr(line, "Title: ") != NULL) {
            metadata->title = strdup(line + 7);
        } else if (strstr(line, "Author: ") != NULL) {
            metadata->author = strdup(line + 8);
        } else if (strstr(line, "Date: ") != NULL) {
            metadata->date = strdup(line + 6);
        } else if (strstr(line, "Description: ") != NULL) {
            metadata->description = strdup(line + 13);
        }
    }

    fclose(fp);
    return metadata;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct Metadata *metadata = extract_metadata(argv[1]);

    if (metadata == NULL) {
        printf("Could not extract metadata from file.\n");
        return 1;
    }

    printf("Title: %s\n", metadata->title);
    printf("Author: %s\n", metadata->author);
    printf("Date: %s\n", metadata->date);
    printf("Description: %s\n", metadata->description);

    free(metadata->title);
    free(metadata->author);
    free(metadata->date);
    free(metadata->description);
    free(metadata);

    return 0;
}