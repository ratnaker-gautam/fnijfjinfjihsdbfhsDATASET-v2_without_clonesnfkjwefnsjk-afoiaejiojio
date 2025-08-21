//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    struct Resume* next;
} Resume;

void parseResume(char* resumeText)
{
    Resume* head = NULL;
    char* name = NULL;
    char* experience = NULL;

    // Split the resume text into name and experience sections
    char* delimiter = strstr(resumeText, "Experience:");
    if (delimiter)
    {
        name = strtok(resumeText, delimiter);
        experience = delimiter + 1;
    }

    // Create a new resume node
    Resume* newNode = malloc(sizeof(Resume));
    newNode->next = head;
    head = newNode;

    // Fill the node with the name and experience
    strcpy(newNode->name, name);
    strcpy(newNode->experience, experience);

    // Repeat for the remaining nodes
    while ((delimiter = strstr(experience, "Experience:")) != NULL)
    {
        newNode = malloc(sizeof(Resume));
        newNode->next = head;
        head = newNode;

        experience = delimiter + 1;
        strcpy(newNode->name, name);
        strcpy(newNode->experience, experience);
    }

    // Print the resume nodes
    Resume* current = head;
    while (current)
    {
        printf("Name: %s\n", current->name);
        printf("Experience: %s\n", current->experience);
        printf("\n");
        current = current->next;
    }
}

int main()
{
    char* resumeText = "John Doe\nExperience:\nSoftware Engineer at Google\n\nJane Doe\nExperience:\nMarketing Manager at Apple";

    parseResume(resumeText);

    return 0;
}