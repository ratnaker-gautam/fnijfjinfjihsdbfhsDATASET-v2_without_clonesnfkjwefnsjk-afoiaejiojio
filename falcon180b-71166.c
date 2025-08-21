//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char* filename;
    char* author;
    char* title;
    int year;
} Metadata;

void extract_metadata(Metadata* metadata, char* line) {
    char* token = strtok(line, ":");
    while (token!= NULL) {
        if (strcmp(token, "filename") == 0) {
            metadata->filename = strdup(strtok(NULL, ":"));
        } else if (strcmp(token, "author") == 0) {
            metadata->author = strdup(strtok(NULL, ":"));
        } else if (strcmp(token, "title") == 0) {
            metadata->title = strdup(strtok(NULL, ":"));
        } else if (strcmp(token, "year") == 0) {
            metadata->year = atoi(strtok(NULL, ":"));
        }
        token = strtok(NULL, ":");
    }
}

int main() {
    FILE* file = fopen("metadata.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Metadata metadata;
    int line_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line_count >= MAX_LINES) {
            printf("Error: too many lines\n");
            fclose(file);
            return 1;
        }
        extract_metadata(&metadata, line);
        line_count++;
    }

    printf("Filename: %s\n", metadata.filename);
    printf("Author: %s\n", metadata.author);
    printf("Title: %s\n", metadata.title);
    printf("Year: %d\n", metadata.year);

    fclose(file);
    return 0;
}