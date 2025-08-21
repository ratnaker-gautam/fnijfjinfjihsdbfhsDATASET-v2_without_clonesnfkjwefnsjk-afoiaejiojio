//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORDS 50
#define MAX_LINE_LENGTH 1024

// Define keywords to search for
char* keywords[MAX_KEYWORDS] = {"programmer", "developer", "engineer", "software", "coding", "programming", "java", "c++", "python", "ruby"};

int search_keywords(char* line) {
    int i;
    for (i = 0; i < MAX_KEYWORDS; i++) {
        if (strstr(line, keywords[i])!= NULL) {
            return 1;
        }
    }
    return 0;
}

void parse_line(char* line) {
    char* token;
    int i;
    for (i = 0; i < MAX_LINE_LENGTH; i++) {
        if (line[i] == '\n') {
            line[i] = '\0';
        }
    }
    token = strtok(line, " ");
    while (token!= NULL) {
        if (search_keywords(token)) {
            printf("%s\n", token);
        }
        token = strtok(NULL, " ");
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_line(line);
    }
    fclose(file);
    return 0;
}