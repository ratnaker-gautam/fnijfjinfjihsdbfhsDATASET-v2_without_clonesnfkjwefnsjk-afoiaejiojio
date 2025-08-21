//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume {
    char name[MAX_NAME_LENGTH];
    int age;
    char occupation[MAX_NAME_LENGTH];
    char education[MAX_NAME_LENGTH];
    char skills[MAX_NAME_LENGTH];
} Resume;

void parse_resume(Resume *resume) {
    char line[MAX_NAME_LENGTH];

    // Read the resume line by line
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        return;
    }

    // Get the resume's name
    getline(line, MAX_NAME_LENGTH, fp);
    strcpy(resume->name, line);

    // Get the resume's age
    getline(line, MAX_NAME_LENGTH, fp);
    resume->age = atoi(line);

    // Get the resume's occupation
    getline(line, MAX_NAME_LENGTH, fp);
    strcpy(resume->occupation, line);

    // Get the resume's education
    getline(line, MAX_NAME_LENGTH, fp);
    strcpy(resume->education, line);

    // Get the resume's skills
    getline(line, MAX_NAME_LENGTH, fp);
    strcpy(resume->skills, line);

    fclose(fp);
}

int main() {
    Resume resume;
    parse_resume(&resume);

    // Print the resume information
    printf("Name: %s\n", resume.name);
    printf("Age: %d\n", resume.age);
    printf("Occupation: %s\n", resume.occupation);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);

    return 0;
}