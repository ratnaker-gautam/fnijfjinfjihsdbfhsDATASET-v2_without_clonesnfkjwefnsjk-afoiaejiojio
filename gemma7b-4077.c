//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void parse_resume(char *resume)
{
    char *name = strchr(resume, "Name:");
    char *email = strchr(resume, "Email:");
    char *phone = strchr(resume, "Phone:");
    char *summary = strchr(resume, "Summary:");

    if (name)
    {
        name = name + 5;
        printf("Name: %s\n", name);
    }

    if (email)
    {
        email = email + 6;
        printf("Email: %s\n", email);
    }

    if (phone)
    {
        phone = phone + 6;
        printf("Phone: %s\n", phone);
    }

    if (summary)
    {
        summary = summary + 8;
        printf("Summary: %s\n", summary);
    }
}

int main()
{
    char resume[] = "Jane Doe\n"
                      "123 Main St.\n"
                      "New York, NY 10001\n"
                      "phone@example.com\n"
                      "555-123-4567\n"
                      "Summary: Experienced professional with a strong background in marketing and communications."
                      "\n"
                      "John Doe\n"
                      "456 Oak Ave.\n"
                      "Los Angeles, CA 90012\n"
                      "john.doe@gmail.com\n"
                      "123-456-7890\n"
                      "Summary: Highly motivated individual with a proven ability to drive results."
                      "\n";

    parse_resume(resume);

    return 0;
}