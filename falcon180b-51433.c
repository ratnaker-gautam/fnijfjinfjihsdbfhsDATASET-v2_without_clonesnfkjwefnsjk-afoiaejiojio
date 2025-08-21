//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    int line;
    int column;
} Variable;

int main(int argc, char **argv) {
    FILE *fp;
    char line[1024];
    char *p;
    int line_num = 1;
    int column_num = 0;
    Variable var;

    if (argc!= 3) {
        printf("Usage: %s <filename> <varname>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        p = strtok(line, " \t\r\n");
        while (p!= NULL) {
            if (strcmp(p, argv[2]) == 0) {
                var.name = argv[2];
                var.line = line_num;
                var.column = column_num + strlen(p) + 1;
                printf("Variable name: %s\n", var.name);
                printf("Line number: %d\n", var.line);
                printf("Column number: %d\n", var.column);
                break;
            }
            p = strtok(NULL, " \t\r\n");
        }
        line_num++;
        column_num += strlen(line) - 1;
    }

    fclose(fp);
    return 0;
}