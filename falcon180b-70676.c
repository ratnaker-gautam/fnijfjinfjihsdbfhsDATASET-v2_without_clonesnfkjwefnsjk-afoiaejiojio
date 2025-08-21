//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int num_lines;
    int checksum;
} LineInfo;

int get_checksum(char *line)
{
    int checksum = 0;
    int i;
    for (i = 0; line[i]!= '\0'; i++) {
        checksum += line[i];
    }
    return checksum;
}

int main()
{
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    LineInfo lines[MAX_NUM_LINES];
    int i;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: too many lines in input file.\n");
            exit(1);
        }
        lines[num_lines].line = strdup(line);
        lines[num_lines].num_lines = num_lines + 1;
        lines[num_lines].checksum = get_checksum(line);
        num_lines++;
    }

    fclose(fp);

    for (i = 0; i < num_lines; i++) {
        printf("Line %d: %s\n", lines[i].num_lines, lines[i].line);
        printf("Checksum: %d\n", lines[i].checksum);
        printf("\n");
    }

    return 0;
}