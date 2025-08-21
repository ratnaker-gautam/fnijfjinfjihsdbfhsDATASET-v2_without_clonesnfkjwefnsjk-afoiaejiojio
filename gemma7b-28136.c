//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_YEARS 10

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    int experience_years;
    char** skills;
} Resume;

void parse_resume(char* resume_text)
{
    // Allocate memory for the resume structure
    Resume* resume = malloc(sizeof(Resume));

    // Extract the name from the resume text
    char* name_start = strstr(resume_text, "Name:");
    char* name_end = strstr(name_start, ":");
    strcpy(resume->name, name_start + 5);

    // Extract the experience years from the resume text
    char* experience_start = strstr(resume_text, "Experience:");
    char* experience_end = strstr(experience_start, ":");
    resume->experience_years = atoi(experience_start + 9);

    // Extract the skills from the resume text
    char* skills_start = strstr(resume_text, "Skills:");
    char* skills_end = strstr(skills_start, ":");
    resume->skills = malloc(sizeof(char*) * MAX_EXPERIENCE_YEARS);
    int i = 0;
    for (char* skill = skills_start + 6; skill != skills_end; skill++)
    {
        resume->skills[i++] = strdup(skill);
    }

    // Print the resume information
    printf("Name: %s\n", resume->name);
    printf("Experience years: %d\n", resume->experience_years);
    printf("Skills:\n");
    for (int i = 0; resume->skills[i] != NULL; i++)
    {
        printf("%s\n", resume->skills[i]);
    }

    // Free the memory allocated for the resume structure
    free(resume);
}

int main()
{
    // Parse the resume text
    parse_resume("John Doe\nExperience: 5 years\nSkills: Java, C++, Python");

    return 0;
}