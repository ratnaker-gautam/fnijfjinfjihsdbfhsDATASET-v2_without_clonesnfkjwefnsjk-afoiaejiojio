//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_LENGTH 1000
#define MAX_TOKEN_LENGTH 100
#define MAX_KEYWORDS 20

typedef struct {
    char *keyword;
    int value;
} Keyword;

int main() {
    char resume[MAX_RESUME_LENGTH];
    char token[MAX_TOKEN_LENGTH];
    int i, j, num_tokens = 0;
    FILE *fp;
    Keyword keywords[] = {{"Education", 1}, {"Experience", 2}, {"Skills", 3}, {"Projects", 4}, {"Certifications", 5}};
    int num_keywords = sizeof(keywords) / sizeof(Keyword);

    // Open the resume file for reading
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open resume file.\n");
        exit(1);
    }

    // Read the resume into a string
    fseek(fp, 0, SEEK_END);
    int resume_length = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    fread(resume, 1, resume_length, fp);
    fclose(fp);

    // Tokenize the resume
    char *pos = strtok(resume, " \n\t\r\f\v");
    while (pos!= NULL) {
        if (num_tokens >= MAX_TOKEN_LENGTH) {
            printf("Error: too many tokens in resume.\n");
            exit(1);
        }
        strcpy(token, pos);
        for (i = 0; i < strlen(token); i++) {
            if (!isalnum(token[i])) {
                token[i] = '\0';
            }
        }
        num_tokens++;
        pos = strtok(NULL, " \n\t\r\f\v");
    }

    // Count the number of keywords in the resume
    int num_keywords_found = 0;
    for (i = 0; i < num_keywords; i++) {
        for (j = 0; j < num_tokens; j++) {
            if (strcmp(token[j], keywords[i].keyword) == 0) {
                num_keywords_found++;
                break;
            }
        }
    }

    // Print the results
    printf("Number of keywords found: %d\n", num_keywords_found);
    for (i = 0; i < num_keywords; i++) {
        if (num_keywords_found & (1 << i)) {
            printf("Keyword %d found.\n", keywords[i].value);
        } else {
            printf("Keyword %d not found.\n", keywords[i].value);
        }
    }

    return 0;
}