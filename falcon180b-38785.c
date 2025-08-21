//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_COMPANY_LENGTH 100
#define MAX_POSITION_LENGTH 100
#define MAX_EDUCATION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char company[MAX_COMPANY_LENGTH];
    char position[MAX_POSITION_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
} Resume;

Resume parseResume(char* input) {
    Resume resume;
    char* nameStart = strstr(input, "Name: ");
    char* companyStart = strstr(input, "Company: ");
    char* positionStart = strstr(input, "Position: ");
    char* educationStart = strstr(input, "Education: ");

    if (nameStart == NULL || companyStart == NULL || positionStart == NULL || educationStart == NULL) {
        printf("Invalid resume format.\n");
        exit(1);
    }

    nameStart += strlen("Name: ");
    companyStart += strlen("Company: ");
    positionStart += strlen("Position: ");
    educationStart += strlen("Education: ");

    strncpy(resume.name, nameStart, MAX_NAME_LENGTH);
    strncpy(resume.company, companyStart, MAX_COMPANY_LENGTH);
    strncpy(resume.position, positionStart, MAX_POSITION_LENGTH);
    strncpy(resume.education, educationStart, MAX_EDUCATION_LENGTH);

    return resume;
}

int main() {
    char input[1000];
    printf("Enter resume:\n");
    fgets(input, 1000, stdin);

    Resume resume = parseResume(input);
    printf("Name: %s\n", resume.name);
    printf("Company: %s\n", resume.company);
    printf("Position: %s\n", resume.position);
    printf("Education: %s\n", resume.education);

    return 0;
}