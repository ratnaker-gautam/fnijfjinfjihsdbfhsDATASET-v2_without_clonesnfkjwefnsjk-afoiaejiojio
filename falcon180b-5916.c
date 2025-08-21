//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILENAME_LENGTH 256
#define MAX_KEYWORDS 100

typedef struct {
    char *filename;
    time_t mtime;
    char **keywords;
    int num_keywords;
} FileMetadata;

void read_keywords_from_file(const char *filename, char ***keywords, int *num_keywords) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int keyword_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, f)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }
        char *keyword = strtok(line, ",.!?;:\"'");
        while (keyword!= NULL) {
            if (keyword_count >= *num_keywords) {
                *num_keywords += 10;
                *keywords = realloc(*keywords, sizeof(char *) * *num_keywords);
            }
            (*keywords)[keyword_count++] = strdup(keyword);
            keyword = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(f);
}

void print_file_metadata(const FileMetadata *metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Last modified: %s", ctime(&metadata->mtime));
    printf("Keywords:\n");
    for (int i = 0; i < metadata->num_keywords; i++) {
        printf("- %s\n", metadata->keywords[i]);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char **keywords = NULL;
    int num_keywords = 0;
    read_keywords_from_file("keywords.txt", &keywords, &num_keywords);

    FileMetadata metadata;
    metadata.filename = argv[1];
    metadata.mtime = time(NULL);
    metadata.keywords = keywords;
    metadata.num_keywords = num_keywords;

    print_file_metadata(&metadata);

    for (int i = 0; i < metadata.num_keywords; i++) {
        free(metadata.keywords[i]);
    }
    free(metadata.keywords);

    return 0;
}