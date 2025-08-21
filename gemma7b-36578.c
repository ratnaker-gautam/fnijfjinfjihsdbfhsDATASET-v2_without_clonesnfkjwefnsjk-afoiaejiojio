//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume)
{
    char *name, *position, *email, *phone, *summary, *skills;
    int i = 0, flag = 0, found = 0;

    name = malloc(20);
    position = malloc(20);
    email = malloc(20);
    phone = malloc(20);
    summary = malloc(200);
    skills = malloc(100);

    while (resume[i] != '\0')
    {
        if (flag == 0)
        {
            if (strstr(resume, "Name:") != NULL)
            {
                flag = 1;
                name = strstr(resume, "Name:") + 5;
            }
        }
        else if (flag == 1)
        {
            if (strstr(resume, "Position:") != NULL)
            {
                position = strstr(resume, "Position:") + 9;
                found = 1;
            }
        }
        else if (flag == 2)
        {
            if (strstr(resume, "Email:") != NULL)
            {
                email = strstr(resume, "Email:") + 6;
            }
        }
        else if (flag == 3)
        {
            if (strstr(resume, "Phone:") != NULL)
            {
                phone = strstr(resume, "Phone:") + 6;
            }
        }
        else if (flag == 4)
        {
            if (strstr(resume, "Summary:") != NULL)
            {
                summary = strstr(resume, "Summary:") + 8;
            }
        }
        else if (flag == 5)
        {
            if (strstr(resume, "Skills:") != NULL)
            {
                skills = strstr(resume, "Skills:") + 6;
            }
        }

        i++;
    }

    if (found)
    {
        printf("Name: %s\n", name);
        printf("Position: %s\n", position);
        printf("Email: %s\n", email);
        printf("Phone: %s\n", phone);
        printf("Summary:\n%s\n", summary);
        printf("Skills:\n%s\n", skills);
    }
    else
    {
        printf("Error parsing resume.\n");
    }

    free(name);
    free(position);
    free(email);
    free(phone);
    free(summary);
    free(skills);
}

int main()
{
    char resume[] = "Jane Doe\nPosition: Software Engineer\nEmail: jane.doe@example.com\nPhone: (123) 456-7890\nSummary:\nJane Doe is a highly motivated software engineer with a strong background in Java and C++.\nSkills:\nJava, C++, Python, SQL, NoSQL";

    parse_resume(resume);

    return 0;
}