//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000
#define MAX_NAME_LENGTH 50
#define MAX_EDUCATION_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

Resume parseResume(char* input) {
    char* nameStart = strstr(input, "Name:");
    char* educationStart = strstr(input, "Education:");
    char* experienceStart = strstr(input, "Experience:");

    if (nameStart == NULL || educationStart == NULL || experienceStart == NULL) {
        return (Resume) { "", "", "" };
    }

    Resume resume = { "", "", "" };

    int nameLength = 0;
    while (nameStart[nameLength]!= '\n') {
        resume.name[nameLength] = nameStart[nameLength];
        nameLength++;
    }
    resume.name[nameLength] = '\0';

    int educationLength = 0;
    while (educationStart[educationLength]!= '\n') {
        resume.education[educationLength] = educationStart[educationLength];
        educationLength++;
    }
    resume.education[educationLength] = '\0';

    int experienceLength = 0;
    while (experienceStart[experienceLength]!= '\n') {
        resume.experience[experienceLength] = experienceStart[experienceLength];
        experienceLength++;
    }
    resume.experience[experienceLength] = '\0';

    return resume;
}

int main() {
    char input[MAX_RESUME_LENGTH];
    printf("Enter a resume:\n");
    fgets(input, MAX_RESUME_LENGTH, stdin);

    Resume resume = parseResume(input);

    printf("Name: %s\n", resume.name);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    return 0;
}