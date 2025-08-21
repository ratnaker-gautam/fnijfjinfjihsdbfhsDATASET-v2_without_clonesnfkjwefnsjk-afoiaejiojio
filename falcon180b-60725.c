//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_TITLE_LENGTH 100
#define MAX_COMPANY_LENGTH 100
#define MAX_EDUCATION_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char title[MAX_TITLE_LENGTH];
    char company[MAX_COMPANY_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
} Resume;

Resume parseResume(char* resumeText) {
    Resume result;
    char* currentLine = strtok(resumeText, "\n");

    while (currentLine!= NULL) {
        if (strstr(currentLine, "Name:")!= NULL) {
            strcpy(result.name, strtok(currentLine, ":"));
        } else if (strstr(currentLine, "Title:")!= NULL) {
            strcpy(result.title, strtok(currentLine, ":"));
        } else if (strstr(currentLine, "Company:")!= NULL) {
            strcpy(result.company, strtok(currentLine, ":"));
        } else if (strstr(currentLine, "Education:")!= NULL) {
            strcpy(result.education, strtok(currentLine, ":"));
        }

        currentLine = strtok(NULL, "\n");
    }

    return result;
}

int main() {
    char resumeText[] = "Name: John Doe\n"
                        "Title: Software Engineer\n"
                        "Company: Google\n"
                        "Education: Bachelor's Degree in Computer Science\n";

    Resume parsedResume = parseResume(resumeText);

    printf("Name: %s\n", parsedResume.name);
    printf("Title: %s\n", parsedResume.title);
    printf("Company: %s\n", parsedResume.company);
    printf("Education: %s\n", parsedResume.education);

    return 0;
}