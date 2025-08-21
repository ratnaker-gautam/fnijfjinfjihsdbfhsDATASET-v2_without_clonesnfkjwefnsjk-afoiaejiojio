//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char name[50];
    char position[50];
    char company[50];
    int years_experience;
    bool is_current;
} Job;

void parse_line(char *line, Job *current_job) {
    char *token;
    char delimiter[] = "[|]";
    char *tokenized_line[5];
    int i = 0;

    token = strtok(line, delimiter);
    strcpy(current_job->name, token);

    token = strtok(NULL, delimiter);
    strcpy(current_job->position, token);

    token = strtok(NULL, delimiter);
    strcpy(current_job->company, token);

    token = strtok(NULL, delimiter);
    current_job->years_experience = atoi(token);

    token = strtok(NULL, delimiter);
    if (strcmp(token, "Current") == 0)
        current_job->is_current = true;
    else
        current_job->is_current = false;
}

int main() {
    char *resume_text = "John Doe | Software Engineer | Microsoft | 5 years | Current\
                         Jane Doe | Data Analyst | IBM | 3 years | Past\
                         John Doe | Senior Software Engineer | Google | 8 years | Current";

    char *token;
    char *line;
    char delimiter[] = "[|\n]";
    char *tokenized_resume[100];
    int num_jobs = 0;
    Job jobs[100];

    line = strtok(resume_text, delimiter);

    while (line != NULL) {
        tokenized_resume[num_jobs] = strdup(line);
        num_jobs++;
        line = strtok(NULL, delimiter);
    }

    for (int i = 0; i < num_jobs; i++) {
        Job current_job;
        parse_line(tokenized_resume[i], &current_job);
        printf("Name: %s\n", current_job.name);
        printf("Position: %s\n", current_job.position);
        printf("Company: %s\n", current_job.company);
        printf("Years of Experience: %d\n", current_job.years_experience);
        printf("Is Current Job: %s\n", current_job.is_current ? "Yes" : "No");
        printf("\n");
    }

    for (int i = 0; i < num_jobs; i++)
        free(tokenized_resume[i]);

    free(tokenized_resume);

    return 0;
}