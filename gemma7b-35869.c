//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to parse a resume in a post-apocalyptic style
int parseResume(char *resumeText)
{
    // Extract the candidate's name
    char *name = strstr(resumeText, "Name:");
    if (name)
    {
        name = name + 5; // Skip the "Name:" label
        printf("Candidate's name: %s\n", name);
    }

    // Extract the candidate's occupation
    char *occupation = strstr(resumeText, "Occupation:");
    if (occupation)
    {
        occupation = occupation + 9; // Skip the "Occupation:" label
        printf("Candidate's occupation: %s\n", occupation);
    }

    // Extract the candidate's skills
    char *skills = strstr(resumeText, "Skills:");
    if (skills)
    {
        skills = skills + 6; // Skip the "Skills:" label
        printf("Candidate's skills: %s\n", skills);
    }

    // Extract the candidate's experience
    char *experience = strstr(resumeText, "Experience:");
    if (experience)
    {
        experience = experience + 9; // Skip the "Experience:" label
        printf("Candidate's experience: %s\n", experience);
    }

    return 0;
}

int main()
{
    // Sample resume text
    char resumeText[] = "Name: John Doe\nOccupation: Post-apocalyptic survivor\nSkills: Survival, scavenging, firearms\nExperience: Former soldier, survivor of the Great Cataclysm";

    // Parse the resume
    parseResume(resumeText);

    return 0;
}