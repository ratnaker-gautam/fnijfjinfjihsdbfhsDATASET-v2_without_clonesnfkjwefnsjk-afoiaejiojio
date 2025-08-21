//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_NAME_SIZE 64
#define MAX_COMPANY_SIZE 64
#define MAX_POSITION_SIZE 64

typedef struct {
    char name[MAX_NAME_SIZE];
    char company[MAX_COMPANY_SIZE];
    char position[MAX_POSITION_SIZE];
} job_t;

int main(void) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char delim[] = ",";
    job_t job;
    int count = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (count == 0) {
            // First line contains name
            strcpy(job.name, line);
        } else if (count == 1) {
            // Second line contains company
            strcpy(job.company, line);
        } else if (count == 2) {
            // Third line contains position
            strcpy(job.position, line);
        }
        count++;
    }

    fclose(fp);

    // Print parsed data
    printf("Name: %s\n", job.name);
    printf("Company: %s\n", job.company);
    printf("Position: %s\n", job.position);

    return 0;
}