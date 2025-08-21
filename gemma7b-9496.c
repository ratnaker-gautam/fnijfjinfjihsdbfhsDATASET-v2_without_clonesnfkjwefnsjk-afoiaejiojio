//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text)
{
    // Allocate memory for parsed data
    char *parsed_data = malloc(1024);

    // Extract candidate name
    char *name = strstr(resume_text, "Name:");
    if (name)
    {
        name = name + 5;
        strcpy(parsed_data, name);
    }

    // Extract education
    char *education = strstr(resume_text, "Education:");
    if (education)
    {
        education = education + 9;
        strcpy(parsed_data + strlen(parsed_data), education);
    }

    // Extract experience
    char *experience = strstr(resume_text, "Experience:");
    if (experience)
    {
        experience = experience + 9;
        strcpy(parsed_data + strlen(parsed_data), experience);
    }

    // Print parsed data
    printf("Candidate Name: %s\n", parsed_data);
    printf("Education: %s\n", parsed_data + strlen(parsed_data));
    printf("Experience: %s\n", parsed_data + strlen(parsed_data) + strlen(experience));
}

int main()
{
    // Example resume text
    char resume_text[] = "John Doe\n"
                             "123 Main St.\n"
                             "New York, NY 10001\n"
                             "\n"
                             "Education:\n"
                             "Bachelor of Arts in English, University of Oxford\n"
                             "Master of Arts in Literature, University of Cambridge\n"
                             "\n"
                             "Experience:\n"
                             "Software Engineer, Google Inc.\n"
                             "New York, NY\n"
                             "2018-2022\n"
                             "Designed and developed software applications for Google's internal use\n"
                             "\n"
                             "Junior Software Engineer, Microsoft Corp.\n"
                             "New York, NY\n"
                             "2016-2018\n"
                             "Designed and developed software applications for Microsoft's internal use\n";

    parse_resume(resume_text);

    return 0;
}