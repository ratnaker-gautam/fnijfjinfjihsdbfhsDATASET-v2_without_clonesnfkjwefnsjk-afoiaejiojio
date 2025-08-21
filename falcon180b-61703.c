//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_WORDS 100

typedef struct {
    char name[100];
    int experience;
    char education[100];
    char skills[100];
} Resume;

Resume parseResume(char* resumeText) {
    Resume result;
    memset(&result, 0, sizeof(Resume));

    char* line = strtok(resumeText, "\n");
    int lineCount = 0;

    while (line!= NULL && lineCount < MAX_LINES) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(result.name, line + 6);
        } else if (strncmp(line, "Experience:", 10) == 0) {
            sscanf(line + 10, "%d", &result.experience);
        } else if (strncmp(line, "Education:", 9) == 0) {
            strcpy(result.education, line + 9);
        } else if (strncmp(line, "Skills:", 6) == 0) {
            strcpy(result.skills, line + 6);
        }

        line = strtok(NULL, "\n");
        lineCount++;
    }

    return result;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Experience: %d\n", resume.experience);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    char resumeText[10000];
    printf("Enter resume text:\n");
    fgets(resumeText, 10000, stdin);

    Resume resume = parseResume(resumeText);
    printResume(resume);

    return 0;
}