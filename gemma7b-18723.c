//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define a function to parse a resume
    int parse_resume(char *resume_text)
    {
        // Extract the candidate's name
        char *name = strstr(resume_text, "Name:");
        if (name)
        {
            name = name + 5; // Skip the "Name:" label
            printf("Candidate's name: %s\n", name);
        }

        // Extract the candidate's address
        char *address = strstr(resume_text, "Address:");
        if (address)
        {
            address = address + 8; // Skip the "Address:" label
            printf("Candidate's address: %s\n", address);
        }

        // Extract the candidate's email address
        char *email = strstr(resume_text, "Email:");
        if (email)
        {
            email = email + 6; // Skip the "Email:" label
            printf("Candidate's email address: %s\n", email);
        }

        // Extract the candidate's phone number
        char *phone = strstr(resume_text, "Phone:");
        if (phone)
        {
            phone = phone + 6; // Skip the "Phone:" label
            printf("Candidate's phone number: %s\n", phone);
        }

        return 0;
    }

    // Get the resume text from the user
    char resume_text[1000];
    printf("Enter the resume text: ");
    fgets(resume_text, 1000, stdin);

    // Parse the resume
    parse_resume(resume_text);

    return 0;
}