//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define MAX_NUM_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 50

typedef struct {
    char keyword[MAX_KEYWORD_LENGTH];
    int count;
} Keyword;

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    int experience;
    int numKeywords;
    Keyword keywords[MAX_NUM_KEYWORDS];
} Candidate;

void readResume(FILE *fp, Candidate *candidate) {
    char line[MAX_STRING_LENGTH];
    char *token;
    int i = 0;

    while (fgets(line, MAX_STRING_LENGTH, fp)!= NULL) {
        token = strtok(line, ",.?!:;\"'()[]{}<>");
        while (token!= NULL) {
            if (i >= MAX_NUM_KEYWORDS) {
                break;
            }
            if (strlen(token) > MAX_KEYWORD_LENGTH) {
                break;
            }
            strcpy(candidate->keywords[i].keyword, token);
            candidate->keywords[i].count++;
            i++;
            token = strtok(NULL, ",.?!:;\"'()[]{}<>");
        }
    }

    candidate->numKeywords = i;
}

void printCandidate(Candidate *candidate) {
    printf("Name: %s\n", candidate->name);
    printf("Age: %d\n", candidate->age);
    printf("Experience: %d\n", candidate->experience);
    printf("Keywords:\n");
    for (int i = 0; i < candidate->numKeywords; i++) {
        printf("%s (%d)\n", candidate->keywords[i].keyword, candidate->keywords[i].count);
    }
}

int main() {
    FILE *fp;
    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    Candidate candidate;
    readResume(fp, &candidate);
    printCandidate(&candidate);

    fclose(fp);
    return 0;
}