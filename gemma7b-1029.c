//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text)
{
    char *name, *address, *phone, *email, *summary;
    int i = 0;

    // Allocate memory for each pointer
    name = (char *)malloc(50);
    address = (char *)malloc(100);
    phone = (char *)malloc(20);
    email = (char *)malloc(50);
    summary = (char *)malloc(200);

    // Search for key-value pairs in the resume text
    while (resume_text[i] != '\0')
    {
        // Find the key-value pair
        char *key = strstr(resume_text, "Name:");
        char *value = strstr(resume_text, ":") + 1;

        // If the key is "Name", store the value in name
        if (key == strstr(resume_text, "Name:"))
        {
            strcpy(name, value);
        }

        // If the key is "Address", store the value in address
        else if (key == strstr(resume_text, "Address:"))
        {
            strcpy(address, value);
        }

        // If the key is "Phone", store the value in phone
        else if (key == strstr(resume_text, "Phone:"))
        {
            strcpy(phone, value);
        }

        // If the key is "Email", store the value in email
        else if (key == strstr(resume_text, "Email:"))
        {
            strcpy(email, value);
        }

        // If the key is "Summary", store the value in summary
        else if (key == strstr(resume_text, "Summary:"))
        {
            strcpy(summary, value);
        }

        // Increment i to move to the next character in the resume text
        i++;
    }

    // Print the parsed information
    printf("Name: %s\n", name);
    printf("Address: %s\n", address);
    printf("Phone: %s\n", phone);
    printf("Email: %s\n", email);
    printf("Summary: %s\n", summary);

    // Free the allocated memory
    free(name);
    free(address);
    free(phone);
    free(email);
    free(summary);
}

int main()
{
    char *resume_text = "John Doe\n123 Main St\nNew York, NY 10001\n(123) 456-7890\njohn.doe@example.com\nSummary: Experienced software engineer with a strong background in Java and C++.";

    parse_resume(resume_text);

    return 0;
}