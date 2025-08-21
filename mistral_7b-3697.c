//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdint.h>

typedef struct {
    uint64_t lines;
    uint64_t comments;
    uint64_t keywords;
    uint64_t identifiers;
    uint64_t strings;
} stats_t;

void process_file(const char *filename) {
    FILE *fp;
    char buffer[4096];
    char *line_start;
    size_t len;
    bool in_comment = false;
    bool in_string = false;
    stats_t stats = {0};

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        line_start = buffer;
        len = strlen(line_start);

        stats.lines++;

        for (size_t i = 0; i < len; i++) {
            if (isspace(line_start[i])) continue;

            if (in_comment) {
                if (line_start[i] == '*' && (i < len - 1 && line_start[i+1] == '/')) {
                    in_comment = false;
                    i++;
                }
                continue;
            }

            if (in_string) {
                if (line_start[i] == '\'' || line_start[i] == '\"') {
                    in_string = !line_start[i];
                    stats.strings++;
                    continue;
                }
            }

            if (isspace(line_start[i])) continue;

            if (strchr("/*;{}", line_start[i])) {
                stats.comments++;
                continue;
            }

            if (isdigit(line_start[i]) || isalpha(line_start[i]) || line_start[i] == '_') {
                stats.identifiers++;
                if (isalpha(line_start[i])) {
                    if (i < len - 1 && isalpha(line_start[i+1])) {
                        if (line_start[i] != '_') {
                            stats.keywords++;
                        }
                    }
                }
            }
        }

        if (!in_comment && !in_string) {
            stats.lines++;
        }
    }

    fclose(fp);

    printf("File: %s\n", filename);
    printf("Lines: %llu\n", (unsigned long long)stats.lines);
    printf("Comments: %llu\n", (unsigned long long)stats.comments);
    printf("Keywords: %llu\n", (unsigned long long)stats.keywords);
    printf("Identifiers: %llu\n", (unsigned long long)stats.identifiers);
    printf("Strings: %llu\n", (unsigned long long)stats.strings);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file.c>\n", argv[0]);
        return 1;
    }

    process_file(argv[1]);

    return 0;
}