//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char position[50];
    char company[50];
    int years_experience;
} Job;

void extract_job_info(char *line, Job *job) {
    char *token[5];
    int i;

    for (i = 0; i < 5; i++) token[i] = strtok(NULL, "|");

    strcpy(job->name, token[0]);
    strcpy(job->position, token[1]);
    strcpy(job->company, token[2]);
    job->years_experience = atoi(token[3]);
}

int main() {
    FILE *resume_file;
    char line[1024];
    Job current_job;
    int number_of_jobs = 0;

    resume_file = fopen("resume.txt", "r");

    if (resume_file == NULL) {
        printf("Could not open resume file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), resume_file) != NULL) {
        if (strstr(line, "Job Title:") != NULL) {
            extract_job_info(line, &current_job);
            number_of_jobs++;
            if (number_of_jobs > 5) break;
            printf("\nJob %d:\n", number_of_jobs);
            printf("Name: %s\n", current_job.name);
            printf("Position: %s\n", current_job.position);
            printf("Company: %s\n", current_job.company);
            printf("Years of Experience: %d\n", current_job.years_experience);
        }
    }

    fclose(resume_file);
    return 0;
}