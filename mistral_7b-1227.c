//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char position[50];
    char company[50];
    int experience_years;
} Job;

typedef struct {
    Job jobs[10];
    int num_jobs;
} Candidate;

void parse_line(char *line, Candidate *candidate) {
    char key[15], value[100];
    int i;

    sscanf(line, "%s %s %s", key, value);

    if (strcmp(key, "Name") == 0) {
        strcpy(candidate->jobs[candidate->num_jobs].name, value);
    } else if (strcmp(key, "Position") == 0) {
        strcpy(candidate->jobs[candidate->num_jobs].position, value);
    } else if (strcmp(key, "Company") == 0) {
        strcpy(candidate->jobs[candidate->num_jobs].company, value);
        if (isdigit(value[strlen(value) - 1])) {
            sscanf(value, "%s %d", candidate->jobs[candidate->num_jobs].company, &candidate->jobs[candidate->num_jobs].experience_years);
            candidate->num_jobs++;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    Candidate candidate;
    int i;

    if (argc != 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    candidate.num_jobs = 0;

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &candidate);
    }

    printf("---CASE FILE---\n");
    for (i = 0; i < candidate.num_jobs; i++) {
        printf("Name: %s\n", candidate.jobs[i].name);
        printf("Position: %s\n", candidate.jobs[i].position);
        printf("Company: %s (%d years)\n", candidate.jobs[i].company, candidate.jobs[i].experience_years);
        printf("\n");
    }

    fclose(file);
    return 0;
}