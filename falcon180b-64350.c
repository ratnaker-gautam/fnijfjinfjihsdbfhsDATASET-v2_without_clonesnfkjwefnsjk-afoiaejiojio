//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to remove leading and trailing whitespaces from a string
void trim(char *str) {
    char *end;
    if (str == NULL) return;
    end = str + strlen(str) - 1;
    while (isspace(*end)) end--;
    end[1] = '\0';
    while (isspace(*str)) str++;
}

// Function to split a string into tokens
int split(char *str, char delimiter, char **tokens) {
    char *token = strtok(str, delimiter);
    int count = 0;
    while (token!= NULL) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, delimiter);
    }
    return count;
}

// Function to parse a resume line
int parse_resume_line(char *line, char **tokens) {
    int count = split(line, ':', tokens);
    if (count < 2) return 0;
    trim(tokens[0]);
    trim(tokens[1]);
    return 1;
}

// Function to parse a resume section
int parse_resume_section(FILE *file, char *section) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strcasecmp(line, section) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to parse a resume
int parse_resume(FILE *file, char *name, int *skills) {
    char line[MAX_LINE_LENGTH];
    int count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strcasecmp(line, "Skills:") == 0) {
            while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
                if (parse_resume_line(line, skills)) {
                    count++;
                }
                if (count == 10) break;
            }
            break;
        }
    }
    return count;
}

int main() {
    FILE *file;
    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    char name[64];
    int skills[10];
    int count = parse_resume(file, name, skills);
    printf("Name: %s\n", name);
    printf("Skills:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", skills[i]);
    }
    fclose(file);
    return 0;
}