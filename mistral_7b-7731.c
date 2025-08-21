//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define ISLAND_MIN_SIZE 3

void find_islands(char *line, int *start, int *end) {
    int i, j;
    int island_found = 0;
    *start = *end = -1;

    for (i = 0; line[i] != '\0'; i++) {
        if (isupper(line[i])) {
            if (island_found) {
                j = i - 1;
                while (j >= 0 && islower(line[j])) j--;
                *end = i;
                if (i - *start >= ISLAND_MIN_SIZE) {
                    printf("Line %d: [%s]\n", __LINE__ - 13, line + *start);
                    break;
                }
            } else {
                continue;
            }
            island_found = 0;
        } else if (islower(line[i]) && !island_found) {
            *start = i;
            island_found = 1;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    int start, end;

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        find_islands(line, &start, &end);
    }

    fclose(fp);
    return 0;
}