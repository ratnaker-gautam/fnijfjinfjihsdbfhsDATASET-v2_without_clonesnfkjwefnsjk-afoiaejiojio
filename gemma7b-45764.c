//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char summary[MAX_NAME_LENGTH];
} Resume;

void parse_resume(Resume *resume)
{
    char line[MAX_NAME_LENGTH];
    FILE *file = fopen("resume.txt", "r");

    if (file == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    // Read the resume line by line
    while (fgets(line, MAX_NAME_LENGTH, file) != NULL)
    {
        // Parse the line to extract relevant information
        if (strstr(line, "Name:") != NULL)
        {
            strcpy(resume->name, strstr(line, "Name:") + 5);
        }
        else if (strstr(line, "Address:") != NULL)
        {
            strcpy(resume->address, strstr(line, "Address:") + 8);
        }
        else if (strstr(line, "Phone:") != NULL)
        {
            strcpy(resume->phone, strstr(line, "Phone:") + 6);
        }
        else if (strstr(line, "Email:") != NULL)
        {
            strcpy(resume->email, strstr(line, "Email:") + 6);
        }
        else if (strstr(line, "Summary:") != NULL)
        {
            strcpy(resume->summary, strstr(line, "Summary:") + 8);
        }
    }

    fclose(file);
}

int main()
{
    Resume resume;
    parse_resume(&resume);

    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Summary: %s\n", resume.summary);

    return 0;
}