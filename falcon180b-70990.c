//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STR_LEN 1000
#define MAX_NUM_ITEMS 100

typedef struct {
    char str[MAX_STR_LEN];
    int count;
} StringCounter;

int main() {
    FILE *fp;
    char line[MAX_STR_LEN];
    StringCounter strings[MAX_NUM_ITEMS];
    int num_strings = 0;
    int i, j;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_STR_LEN, fp)!= NULL) {
        for (i = 0; i < num_strings; i++) {
            if (strcmp(line, strings[i].str) == 0) {
                strings[i].count++;
                break;
            }
        }

        if (i == num_strings) {
            if (num_strings >= MAX_NUM_ITEMS) {
                printf("Maximum number of strings reached.\n");
                break;
            }

            strcpy(strings[num_strings].str, line);
            strings[num_strings].count = 1;
            num_strings++;
        }
    }

    fclose(fp);

    printf("String\tCount\n");
    for (i = 0; i < num_strings; i++) {
        printf("%s\t%d\n", strings[i].str, strings[i].count);
    }

    return 0;
}