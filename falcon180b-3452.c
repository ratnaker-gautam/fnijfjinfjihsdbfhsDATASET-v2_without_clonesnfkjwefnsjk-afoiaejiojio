//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

struct resume {
    char name[MAX_LINE_LENGTH];
    char position[MAX_LINE_LENGTH];
    char company[MAX_LINE_LENGTH];
    char location[MAX_LINE_LENGTH];
    char date[MAX_LINE_LENGTH];
};

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    struct resume resume;

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    memset(&resume, 0, sizeof(struct resume));

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.name, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.position, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.company, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.location, token);

        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.date, token);

        printf("Name: %s\n", resume.name);
        printf("Position: %s\n", resume.position);
        printf("Company: %s\n", resume.company);
        printf("Location: %s\n", resume.location);
        printf("Date: %s\n\n", resume.date);
    }

    fclose(file);

    return 0;
}