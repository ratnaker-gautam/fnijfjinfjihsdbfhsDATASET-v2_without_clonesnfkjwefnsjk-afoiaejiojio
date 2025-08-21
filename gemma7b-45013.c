//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

void parse_resume(Resume *resume, char *resume_text)
{
    // Extract the name from the resume text
    char *name = strstr(resume_text, "Name:");
    if (name)
    {
        name += 5; // Skip the "Name:" label
        strcpy(resume->name, name);
    }

    // Extract the experience from the resume text
    char *experience = strstr(resume_text, "Experience:");
    if (experience)
    {
        experience += 9; // Skip the "Experience:" label
        strcpy(resume->experience, experience);
    }
}

int main()
{
    // Create a resume structure
    Resume resume;

    // Get the resume text from the user
    char resume_text[MAX_EXPERIENCE_LENGTH];
    printf("Enter the resume text: ");
    fgets(resume_text, MAX_EXPERIENCE_LENGTH, stdin);

    // Parse the resume
    parse_resume(&resume, resume_text);

    // Print the extracted data
    printf("Name: %s\n", resume.name);
    printf("Experience: %s\n", resume.experience);

    return 0;
}