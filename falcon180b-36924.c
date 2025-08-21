//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_KEYWORDS_LENGTH 20
#define MAX_EDUCATION_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 100
#define MAX_SKILLS_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char keywords[MAX_KEYWORDS_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

Resume parseResume(char *resumeText) {
    Resume result;
    char *token;
    int i = 0;

    // Extract name
    result.name[i] = '\0';
    token = strtok(resumeText, "\n");
    strncat(result.name, token, MAX_NAME_LENGTH - 1);
    i++;

    // Extract keywords
    result.keywords[i] = '\0';
    token = strtok(NULL, "\n");
    strncat(result.keywords, token, MAX_KEYWORDS_LENGTH - 1);
    i++;

    // Extract education
    result.education[i] = '\0';
    token = strtok(NULL, "\n");
    strncat(result.education, token, MAX_EDUCATION_LENGTH - 1);
    i++;

    // Extract experience
    result.experience[i] = '\0';
    token = strtok(NULL, "\n");
    strncat(result.experience, token, MAX_EXPERIENCE_LENGTH - 1);
    i++;

    // Extract skills
    result.skills[i] = '\0';
    token = strtok(NULL, "\n");
    strncat(result.skills, token, MAX_SKILLS_LENGTH - 1);

    return result;
}

int main() {
    char *resumeText = "John Doe\nSoftware Engineer\nBachelor of Science in Computer Science\n5 years of experience\nC, C++, Java\n";
    Resume resume = parseResume(resumeText);

    printf("Name: %s\n", resume.name);
    printf("Keywords: %s\n", resume.keywords);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);

    return 0;
}