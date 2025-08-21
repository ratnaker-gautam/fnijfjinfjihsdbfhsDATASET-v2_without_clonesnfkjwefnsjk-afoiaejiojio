//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000
#define MAX_NAME_LENGTH 100
#define MAX_ADDRESS_LENGTH 200
#define MAX_EXPERIENCE_LENGTH 500
#define MAX_EDUCATION_LENGTH 500
#define MAX_SKILLS_LENGTH 500

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

Resume parseResume(char* resumeText) {
    Resume result = {0};
    char* token = strtok(resumeText, ";");
    int i = 0;

    while (token!= NULL) {
        if (i == 0) {
            strcpy(result.name, token);
        } else if (i == 1) {
            strcpy(result.address, token);
        } else if (i == 2) {
            strcpy(result.experience, token);
        } else if (i == 3) {
            strcpy(result.education, token);
        } else if (i == 4) {
            strcpy(result.skills, token);
        }
        i++;
        token = strtok(NULL, ";");
    }

    return result;
}

void printResume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    char resumeText[MAX_RESUME_LENGTH] = "John Doe;123 Main St;3 years experience in software development;BS in Computer Science;C++, Java, Python";
    Resume resume = parseResume(resumeText);
    printResume(resume);

    return 0;
}