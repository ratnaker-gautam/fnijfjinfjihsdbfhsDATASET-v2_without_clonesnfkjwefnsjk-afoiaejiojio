//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 1000
#define MAX_RESUME_LENGTH 10000

typedef struct {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char experience[MAX_WORD_LENGTH];
    char education[MAX_WORD_LENGTH];
    char skills[MAX_WORD_LENGTH];
} Resume;

Resume parseResume(char* resumeText) {
    Resume result;
    char* token;
    char* line;
    int lineNumber = 0;
    int wordCount = 0;
    int fieldCount = 0;

    line = strtok(resumeText, "\n");
    while (line!= NULL) {
        lineNumber++;
        token = strtok(line, " ");
        while (token!= NULL) {
            wordCount++;
            if (fieldCount == 0) {
                strcpy(result.name, token);
            } else if (fieldCount == 1) {
                strcpy(result.email, token);
            } else if (fieldCount == 2) {
                strcpy(result.experience, token);
            } else if (fieldCount == 3) {
                strcpy(result.education, token);
            } else if (fieldCount == 4) {
                strcpy(result.skills, token);
            }
            fieldCount++;
            token = strtok(NULL, " ");
        }
        line = strtok(NULL, "\n");
    }

    if (wordCount < 5 || fieldCount!= 5) {
        printf("Invalid resume format!\n");
        exit(1);
    }

    return result;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    FILE* resumeFile;
    char resumeText[MAX_RESUME_LENGTH];
    Resume resume;

    resumeFile = fopen("resume.txt", "r");
    if (resumeFile == NULL) {
        printf("Could not open resume file!\n");
        exit(1);
    }

    fread(resumeText, 1, MAX_RESUME_LENGTH, resumeFile);
    fclose(resumeFile);

    resume = parseResume(resumeText);
    printResume(resume);

    return 0;
}