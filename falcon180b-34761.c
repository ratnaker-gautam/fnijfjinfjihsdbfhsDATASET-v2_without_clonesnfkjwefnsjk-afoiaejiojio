//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

char *extract_metadata(char *line) {
    char *metadata = NULL;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        if (strncmp(word, "author:", strlen("author:")) == 0) {
            metadata = strdup(word + strlen("author:"));
        } else if (strncmp(word, "title:", strlen("title:")) == 0) {
            metadata = strdup(word + strlen("title:"));
        } else if (strncmp(word, "date:", strlen("date:")) == 0) {
            metadata = strdup(word + strlen("date:"));
        }
        word = strtok(NULL, " ");
    }
    return metadata;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    char metadata[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *p = line;
        while (*p!= '\0' && isspace(*p)) {
            p++;
        }
        if (*p == '\0') {
            continue;
        }
        if (strncmp(p, "metadata:", strlen("metadata:")) == 0) {
            strcpy(metadata, p + strlen("metadata:"));
            break;
        }
    }
    fclose(file);
    char *author = extract_metadata(metadata);
    char *title = extract_metadata(metadata);
    char *date = extract_metadata(metadata);
    printf("Author: %s\n", author);
    printf("Title: %s\n", title);
    printf("Date: %s\n", date);
    free(author);
    free(title);
    free(date);
    return 0;
}