//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX_LINE 1024
#define MAX_NAME 50
#define MAX_SKILL 30

typedef struct {
    char name[MAX_NAME];
    char position[MAX_NAME];
    char company[MAX_NAME];
    char start_year[5];
    char end_year[5];
    char location[MAX_NAME];
    char skills[MAX_SKILL][MAX_NAME];
    int num_skills;
} Job;

void parse_line(char *line, Job *job) {
    char *token;
    int i;

    strcpy(job->name, "");
    strcpy(job->position, "");
    strcpy(job->company, "");
    strcpy(job->start_year, "");
    strcpy(job->end_year, "");
    strcpy(job->location, "");
    job->num_skills = 0;

    token = strtok(line, "|");
    strcpy(job->name, token);

    token = strtok(NULL, "|");
    strcpy(job->position, token);

    token = strtok(NULL, "|");
    strcpy(job->company, token);

    token = strtok(NULL, "|");
    strncpy(job->start_year, token, 4);

    token = strtok(NULL, "|");
    strncpy(job->end_year, token, 4);

    token = strtok(NULL, "|");
    strcpy(job->location, token);

    while (token = strtok(NULL, "|")) {
        if (job->num_skills < MAX_SKILL) {
            strcpy(job->skills[job->num_skills], token);
            job->num_skills++;
        }
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE];
    Job jobs[10];
    int i;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)) {
        parse_line(line, &jobs[i]);
        i++;
    }

    fclose(fp);

    printf("\nNAME\tPOSITION\tCOMPANY\tSTART YEAR\tEND YEAR\tLOCATION\tSKILLS\n");
    for (i = 0; i < 10; i++) {
        printf("%s\t%s\t%s\t%s\t%s\t%s\t",
            jobs[i].name,
            jobs[i].position,
            jobs[i].company,
            jobs[i].start_year,
            jobs[i].end_year,
            jobs[i].location);

        for (int j = 0; j < jobs[i].num_skills; j++) {
            printf("%s\t", jobs[i].skills[j]);
        }
        printf("\n");
    }

    return 0;
}