//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

void process_line(char *line) {
    int len = strlen(line);
    int i, j;
    char temp;

    // Reverse the order of the words
    for (i = 0, j = len - 1; i < len / 2 && j > i; i++, j--) {
        if (line[i] == ' ') {
            i++;
            continue;
        }
        if (line[j] == ' ') {
            j--;
            continue;
        }
        temp = line[i];
        line[i] = line[j];
        line[j] = temp;
    }

    // Capitalize the first letter of each word
    for (i = 0; i < len && line[i] != ' '; i++) {
        if (i == 0) {
            line[i] = toupper(line[i]);
        }
    }

    // Add a period at the end of the line
    line[len] = '.';
    line[len + 1] = '\0';
}

int main() {
    FILE *fp;
    char line[MAX_LEN];
    char *token;
    char temp_line[MAX_LEN];

    fp = fopen("romeo_juliet.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LEN, fp) != NULL) {
        strcpy(temp_line, line);
        process_line(temp_line);
        printf("%s", temp_line);
    }

    fclose(fp);

    return 0;
}