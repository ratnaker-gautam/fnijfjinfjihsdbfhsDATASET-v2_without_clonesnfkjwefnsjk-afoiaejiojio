//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

struct candidate {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    int phone_number;
    int years_of_experience;
};

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    int word_count = 0;
    struct candidate candidates[MAX_WORDS];
    int num_candidates = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ",\n");
        while (token!= NULL) {
            if (word_count >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            strcpy(candidates[word_count].name, token);
            word_count++;
            token = strtok(NULL, ",\n");
        }
    }

    fclose(fp);

    printf("Number of candidates: %d\n", num_candidates);

    for (int i = 0; i < num_candidates; i++) {
        printf("Name: %s\n", candidates[i].name);
        printf("Email: %s\n", candidates[i].email);
        printf("Phone number: %d\n", candidates[i].phone_number);
        printf("Years of experience: %d\n", candidates[i].years_of_experience);
        printf("\n");
    }

    return 0;
}