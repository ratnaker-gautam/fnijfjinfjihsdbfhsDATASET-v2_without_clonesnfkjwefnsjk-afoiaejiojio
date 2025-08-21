//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text)
{
    char *name = NULL;
    char *address = NULL;
    char *phone_number = NULL;
    char *email = NULL;

    // Search for the name, address, phone number, and email in the resume text
    name = strstr(resume_text, "Name:");
    address = strstr(resume_text, "Address:");
    phone_number = strstr(resume_text, "Phone Number:");
    email = strstr(resume_text, "Email:");

    // Extract the values of the above pointers
    if (name)
    {
        name = name + 5; // Skip the "Name:" part
    }
    if (address)
    {
        address = address + 8; // Skip the "Address:" part
    }
    if (phone_number)
    {
        phone_number = phone_number + 12; // Skip the "Phone Number:" part
    }
    if (email)
    {
        email = email + 6; // Skip the "Email:" part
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
    if (email)
    {
        printf("Email: %s\n", email);
    }
}

int main()
{
    char resume_text[] = "John Doe\n123 Main St.\nNew York, NY 10001\n(123) 456-7890\nemail@example.com";

    parse_resume(resume_text);

    return 0;
}