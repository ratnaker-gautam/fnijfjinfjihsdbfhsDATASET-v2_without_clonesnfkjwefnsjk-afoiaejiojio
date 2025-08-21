//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_LINE_LEN 4096
#define MIN_COMMENT_LEN 3

typedef struct {
    char name[64];
    int lines;
} VarStat;

void extract_metadata(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[MAX_LINE_LEN];
    int line_num = 0;
    int comments = 0;
    VarStat vars[128];
    int num_vars = 0;

    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    while (fgets(line, MAX_LINE_LEN, fp) != NULL) {
        line_num++;
        if (line[0] == '/' && (line[1] == '*' || line[1] == '/')) {
            comments++;
            continue;
        }

        for (int i = 0; i < num_vars && strncmp(line, vars[i].name, strlen(vars[i].name)); i++) {}

        if (isalpha(line[0]) && line[strlen(line) - 1] == ';') {
            if (num_vars < sizeof(vars) / sizeof(VarStat)) {
                strncpy(vars[num_vars].name, line, sizeof(vars[num_vars].name));
                vars[num_vars].lines = 1;
                num_vars++;
            }
        } else if (num_vars > 0 && strncmp(line, vars[num_vars - 1].name, strlen(vars[num_vars - 1].name))) {
            vars[num_vars - 1].lines += line_num - (vars[num_vars - 1].lines / comments * comments);
        }

        comments = 0;
    }

    fclose(fp);

    printf("Metadata for '%s':\n", filename);
    for (int i = 0; i < num_vars; i++) {
        double avg_lines_per_comment = (vars[i].lines + 0.0) / (comments + 1.0);
        printf("%s: %d lines, %0.2f lines/comment\n", vars[i].name, vars[i].lines, avg_lines_per_comment);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <C-source-file>\n", argv[0]);
        return 1;
    }

    extract_metadata(argv[1]);
    return 0;
}