//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEY_VALUE_PAIRS 1000

typedef struct {
    char key[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} key_value_pair;

void parse_resume(char *line, int level) {
    if (strlen(line) == 0) {
        return;
    }
    char *key = strtok(line, ":");
    char *value = strtok(NULL, ":");
    if (key!= NULL && value!= NULL) {
        if (level == 0) {
            printf("Key: %s\nValue: %s\n", key, value);
        } else {
            printf("%*sKey: %s\n", level * 4, "", key);
            printf("%*sValue: %s\n", level * 4, "", value);
        }
    }
    char *next_line = strtok(NULL, "\n");
    if (next_line!= NULL) {
        printf("\n");
        parse_resume(next_line, level + 1);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_resume(line, 0);
    }
    fclose(file);
    return 0;
}