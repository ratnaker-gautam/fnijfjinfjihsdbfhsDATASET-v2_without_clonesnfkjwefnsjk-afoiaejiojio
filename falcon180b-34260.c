//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Ada Lovelace
/* C Resume Parsing System */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1000
#define MAX_NAME 50
#define MAX_POSITION 50
#define MAX_EDUCATION 100
#define MAX_SKILLS 100

typedef struct {
    char name[MAX_NAME];
    char position[MAX_POSITION];
    char education[MAX_EDUCATION];
    char skills[MAX_SKILLS];
} Resume;

Resume parseResume(char* input) {
    Resume resume;
    char* token;
    int i = 0;

    strcpy(resume.name, "");
    strcpy(resume.position, "");
    strcpy(resume.education, "");
    strcpy(resume.skills, "");

    token = strtok(input, "\n");
    while (token!= NULL) {
        if (i == 0) {
            strcpy(resume.name, token);
        } else if (i == 1) {
            strcpy(resume.position, token);
        } else if (i == 2) {
            strcpy(resume.education, token);
        } else if (i == 3) {
            strcpy(resume.skills, token);
        }
        i++;
        token = strtok(NULL, "\n");
    }

    return resume;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Position: %s\n", resume.position);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    char input[MAX_LINE];
    Resume resume;

    printf("Enter resume:\n");
    fgets(input, MAX_LINE, stdin);
    resume = parseResume(input);
    printResume(resume);

    return 0;
}