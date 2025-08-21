//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char name[MAX_WORD_LENGTH];
    char title[MAX_WORD_LENGTH];
    char company[MAX_WORD_LENGTH];
    char location[MAX_WORD_LENGTH];
    int year;
} Job;

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Job current_job = {0};
    int in_job_section = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (in_job_section) {
                if (strcmp(token, "at") == 0) {
                    token = strtok(NULL, ",.!?;:");
                    if (token!= NULL) {
                        strncpy(current_job.company, token, MAX_WORD_LENGTH);
                    }
                } else if (strcmp(token, "in") == 0) {
                    token = strtok(NULL, ",.!?;:");
                    if (token!= NULL) {
                        strncpy(current_job.location, token, MAX_WORD_LENGTH);
                    }
                } else if (isdigit(token[0])) {
                    current_job.year = atoi(token);
                }
            } else if (strcmp(token, "Experience") == 0 || strcmp(token, "experience") == 0) {
                in_job_section = 1;
            }
        }
    }

    fclose(fp);

    printf("Name: %s\n", current_job.name);
    printf("Title: %s\n", current_job.title);
    printf("Company: %s\n", current_job.company);
    printf("Location: %s\n", current_job.location);
    printf("Year: %d\n", current_job.year);

    return 0;
}