//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: protected
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

void parse_resume(char *resume)
{
    char *name = NULL;
    char *position = NULL;
    char *summary = NULL;

    // Allocate memory for name, position, and summary
    name = malloc(MAX_NAME_LENGTH);
    position = malloc(MAX_NAME_LENGTH);
    summary = malloc(MAX_NAME_LENGTH);

    // Extract name, position, and summary from resume
    name = strstr(resume, "Name:");
    position = strstr(name, "Position:");
    summary = strstr(position, "Summary:");

    // Print name, position, and summary
    if (name)
    {
        printf("Name: %s\n", name + 5);
    }

    if (position)
    {
        printf("Position: %s\n", position + 9);
    }

    if (summary)
    {
        printf("Summary: %s\n", summary + 9);
    }

    // Free memory allocated for name, position, and summary
    free(name);
    free(position);
    free(summary);
}

int main()
{
    char resume[] = "John Doe\n"
                    "Software Engineer\n"
                    "Summary: Experienced software engineer with 5+ years of experience in developing and maintaining web applications.\n";

    parse_resume(resume);

    return 0;
}