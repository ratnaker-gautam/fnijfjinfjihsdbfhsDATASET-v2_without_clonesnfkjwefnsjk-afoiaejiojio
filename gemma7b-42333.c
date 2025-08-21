//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    int experience_years;
    char resume_text[MAX_NAME_LENGTH];
} Resume;

int main()
{
    Resume resume;
    resume.name[0] = '\0';
    resume.experience_years = 0;
    resume.resume_text[0] = '\0';

    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL)
    {
        return -1;
    }

    // Read resume text from file
    char buffer[MAX_NAME_LENGTH];
    int i = 0;
    while (fgets(buffer, MAX_NAME_LENGTH, fp) != NULL)
    {
        strcat(resume.resume_text, buffer);
        i++;
    }

    // Parse resume text
    char *name_ptr = strstr(resume.resume_text, "Name:");
    if (name_ptr)
    {
        name_ptr += 5; // Skip "Name:" and spaces
        strcpy(resume.name, name_ptr);
    }

    char *experience_ptr = strstr(resume.resume_text, "Experience:");
    if (experience_ptr)
    {
        experience_ptr += 9; // Skip "Experience:" and spaces
        resume.experience_years = atoi(experience_ptr);
    }

    // Print resume information
    printf("Name: %s\n", resume.name);
    printf("Experience years: %d\n", resume.experience_years);

    fclose(fp);
    return 0;
}