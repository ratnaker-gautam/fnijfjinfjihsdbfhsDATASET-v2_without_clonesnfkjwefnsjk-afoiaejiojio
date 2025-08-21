//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <string.h>

int main()
{
    char resume[1000];
    printf("Enter the resume text: ");
    fgets(resume, 1000, stdin);

    // Parse the resume for the following keywords:
    // - "Senior"
    // - "Manager"
    // - "CEO"
    // - "Lawyer"

    int is_senior = 0;
    int is_manager = 0;
    int is_ceo = 0;
    int is_lawyer = 0;

    if (strstr(resume, "Senior") != NULL)
    {
        is_senior = 1;
    }

    if (strstr(resume, "Manager") != NULL)
    {
        is_manager = 1;
    }

    if (strstr(resume, "CEO") != NULL)
    {
        is_ceo = 1;
    }

    if (strstr(resume, "Lawyer") != NULL)
    {
        is_lawyer = 1;
    }

    // Print the results
    printf("Results:\n");
    if (is_senior)
    {
        printf("Senior: YES\n");
    }

    if (is_manager)
    {
        printf("Manager: YES\n");
    }

    if (is_ceo)
    {
        printf("CEO: YES\n");
    }

    if (is_lawyer)
    {
        printf("Lawyer: YES\n");
    }

    return 0;
}