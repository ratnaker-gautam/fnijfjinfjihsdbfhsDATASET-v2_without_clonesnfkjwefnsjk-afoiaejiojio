//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 100

void process_line(char fields[MAX_FIELDS][MAX_FIELD_LENGTH], char *line) {
    char *token;
    int i = 0;

    memset(fields, 0, MAX_FIELDS * MAX_FIELD_LENGTH);

    token = strtok(line, ",");

    while (token && i < MAX_FIELDS) {
        strcpy(fields[i], token);
        token = strtok(NULL, ",");
        i++;
    }

    if (i < MAX_FIELDS) { // Handle incomplete lines
        for (int j = i; j < MAX_FIELDS; j++) {
            strcpy(fields[j], "");
        }
    }

    printf("I'm grateful for %s, %s, %s, %s, %s, %s, %s, %s, %s, %s\n",
           fields[0], fields[1], fields[2], fields[3], fields[4], fields[5],
           fields[6], fields[7], fields[8], fields[9]);
}

int main(int argc, char **argv) {
    FILE *file;
    char line[4096];
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];

    if (argc != 2) {
        printf("Usage: %s <gratitude.csv>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    printf("-------------------\n");
    printf("| Gratitude Messages|\n");
    printf("-------------------\n");

    while (fgets(line, sizeof(line), file)) {
        process_line(fields, line);
    }

    fclose(file);

    return 0;
}