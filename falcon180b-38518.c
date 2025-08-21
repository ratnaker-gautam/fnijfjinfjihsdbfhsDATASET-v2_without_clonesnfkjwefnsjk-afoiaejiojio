//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char name[MAX_LINE_SIZE];
    char education[MAX_LINE_SIZE];
    char experience[MAX_LINE_SIZE];
    char skills[MAX_LINE_SIZE];
} Resume;

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    Resume resume;
    int i;

    // Open the resume file
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening resume file.\n");
        exit(1);
    }

    // Read the name
    fgets(line, MAX_LINE_SIZE, fp);
    strcpy(resume.name, line);

    // Read the education
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        strcat(resume.education, line);
    }

    // Read the experience
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        strcat(resume.experience, line);
    }

    // Read the skills
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        strcat(resume.skills, line);
    }

    // Close the resume file
    fclose(fp);

    // Print the resume
    printf("Name: %s\n", resume.name);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);

    return 0;
}