//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

void parse_resume(char *resume_text)
{
    char *name = NULL;
    char *address = NULL;
    char *phone_number = NULL;
    char *email_address = NULL;

    // Extract the candidate's name
    name = strstr(resume_text, "Name:");
    if (name)
    {
        name += 5; // Skip the "Name:" label
        name = strchr(name, '\n'); // Remove the newline character
    }

    // Extract the candidate's address
    address = strstr(resume_text, "Address:");
    if (address)
    {
        address += 8; // Skip the "Address:" label
        address = strchr(address, '\n'); // Remove the newline character
    }

    // Extract the candidate's phone number
    phone_number = strstr(resume_text, "Phone Number:");
    if (phone_number)
    {
        phone_number += 12; // Skip the "Phone Number:" label
        phone_number = strchr(phone_number, '\n'); // Remove the newline character
    }

    // Extract the candidate's email address
    email_address = strstr(resume_text, "Email Address:");
    if (email_address)
    {
        email_address += 11; // Skip the "Email Address:" label
        email_address = strchr(email_address, '\n'); // Remove the newline character
    }

    // Print the extracted information
    if (name)
    {
        printf("Name: %s\n", name);
    }

    if (address)
    {
        printf("Address: %s\n", address);
    }

    if (phone_number)
    {
        printf("Phone Number: %s\n", phone_number);
    }

    if (email_address)
    {
        printf("Email Address: %s\n", email_address);
    }
}

int main()
{
    char resume_text[] = "Romeo and Juliet\n"
                           "123 Main St.\n"
                           "123-456-7890\n"
                           "romeo@juliet.com\n";

    parse_resume(resume_text);

    return 0;
}