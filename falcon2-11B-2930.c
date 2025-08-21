//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to extract the name, contact number and email address from the resume
void parseResume(char* resume)
{
    int start = 0;
    int end = 0;
    char name[100], contact[20], email[100];
    
    // Iterate through the resume string and find the start and end indices of the name, contact number and email address
    while ((start = resume[start])!= '\0')
    {
        if (start == '\"')
        {
            while ((end = resume[end])!= '\"')
            {
                if (end == '\n' || end == '\0')
                {
                    break;
                }
                end++;
            }
            start++;
            break;
        }
    }
    
    start++;
    
    // Extract the name, contact number and email address
    strncpy(name, resume + start, end - start);
    start += end - start;
    
    while ((start = resume[start])!= '\0')
    {
        if (start == '\"')
        {
            while ((end = resume[end])!= '\"')
            {
                if (end == '\n' || end == '\0')
                {
                    break;
                }
                end++;
            }
            start++;
            break;
        }
    }
    
    start++;
    
    while ((start = resume[start])!= '\0')
    {
        if (start == '\"')
        {
            while ((end = resume[end])!= '\"')
            {
                if (end == '\n' || end == '\0')
                {
                    break;
                }
                end++;
            }
            start++;
            break;
        }
    }
    
    start++;
    
    // Extract the contact number and email address
    strncpy(contact, resume + start, end - start);
    start += end - start;
    
    // Print the extracted information
    printf("Name: %s\n", name);
    printf("Contact: %s\n", contact);
    printf("Email: %s\n", email);
}

int main()
{
    // Sample resume string
    char resume[] = "\"John Doe\", \"123-456-7890\", \"johndoe@example.com\"";
    
    // Parse the resume and print the extracted information
    parseResume(resume);
    
    return 0;
}