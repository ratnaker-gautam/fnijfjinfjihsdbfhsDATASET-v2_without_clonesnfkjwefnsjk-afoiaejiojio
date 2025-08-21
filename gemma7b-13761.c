//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text)
{
    char *name = NULL;
    char *position = NULL;
    char *summary = NULL;
    char *skills = NULL;

    // Find the name, position, summary, and skills sections in the resume text
    name = strstr(resume_text, "Name:");
    position = strstr(resume_text, "Position:");
    summary = strstr(resume_text, "Summary:");
    skills = strstr(resume_text, "Skills:");

    // Extract the data from each section
    if (name)
    {
        name = name + 5; // Skip the "Name:" label
        printf("Name: %s\n", name);
    }

    if (position)
    {
        position = position + 9; // Skip the "Position:" label
        printf("Position: %s\n", position);
    }

    if (summary)
    {
        summary = summary + 9; // Skip the "Summary:" label
        printf("Summary: %s\n", summary);
    }

    if (skills)
    {
        skills = skills + 8; // Skip the "Skills:" label
        printf("Skills: %s\n", skills);
    }
}

int main()
{
    char resume_text[] = "John Doe\nPosition: Software Engineer\nSummary: Experienced software engineer with a strong background in Java and C++. Skilled in software design, implementation, and testing.\nSkills: Java, C++, SQL, Agile methodologies";

    parse_resume(resume_text);

    return 0;
}