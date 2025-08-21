//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 20
#define MAX_KEYWORD_LENGTH 20

// Define the keywords to search for in the resume
char *keywords[MAX_KEYWORDS] = {"computer science", "programming", "software development", "web development", "database management", "java", "c++", "python", "linux", "unix", "windows", "networking", "cloud computing", "artificial intelligence", "machine learning", "data science", "computer engineering", "electrical engineering", "mechanical engineering", "embedded systems"};

int keyword_count = 0;

// Function to count the number of keywords in the resume
void count_keywords() {
    int i = 0;
    while (i < MAX_KEYWORDS) {
        if (keywords[i] == NULL) {
            break;
        }
        i++;
    }
    keyword_count = i;
}

// Function to compare a string with all the keywords
int compare_keywords(char *str) {
    int i = 0;
    while (i < keyword_count) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Function to parse a line of text from the resume
int parse_line(char *line) {
    int i = 0;
    while (i < MAX_KEYWORD_LENGTH) {
        if (isalpha(line[i])) {
            if (compare_keywords(&line[i])) {
                printf("Keyword '%s' found\n", &line[i]);
            }
        }
        i++;
    }
    return 0;
}

// Function to read the resume from a file
void read_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        parse_line(line);
    }
    fclose(fp);
}

// Main function to run the program
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    count_keywords();
    read_resume(argv[1]);
    return 0;
}