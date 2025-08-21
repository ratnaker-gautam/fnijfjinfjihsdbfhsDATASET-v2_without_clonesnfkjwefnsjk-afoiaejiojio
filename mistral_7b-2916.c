//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char position[50];
    char company[50];
    char start_date[11];
    char end_date[11];
} Job;

void parse_job(char *line, Job *job) {
    char *token[5];
    int i;

    for (i = 0; i < 5; i++) {
        token[i] = strtok(line, "|");
        if (token[i] != NULL) {
            switch (i) {
                case 0:
                    strcpy(job->name, token[i]);
                    break;
                case 1:
                    strcpy(job->position, token[i]);
                    break;
                case 2:
                    strcpy(job->company, token[i]);
                    break;
                case 3:
                    strncpy(job->start_date, token[i], 10);
                    job->start_date[10] = '\0';
                    break;
                case 4:
                    strncpy(job->end_date, token[i], 11);
                    job->end_date[10] = '\0';
                    break;
            }
            line = NULL;
            line = strtok(NULL, "|");
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[100];
    Job jobs[10];
    int i = 0;

    if (argc != 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "Job Title") != NULL) {
            parse_job(line, &jobs[i]);
            i++;
        }
    }

    fclose(fp);

    printf("My romantic past:\n");
    for (i = 0; i < 10; i++) {
        printf("Name: %s\n", jobs[i].name);
        printf("Position: %s\n", jobs[i].position);
        printf("Company: %s\n", jobs[i].company);
        printf("Start Date: %s\n", jobs[i].start_date);
        printf("End Date: %s\n", jobs[i].end_date);
        printf("\n");
    }

    return 0;
}