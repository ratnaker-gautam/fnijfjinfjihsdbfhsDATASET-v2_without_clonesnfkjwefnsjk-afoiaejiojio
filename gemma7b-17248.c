//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void parse_resume(char *resume)
{
    char *name, *address, *phone, *email, *summary, *skills;
    int i, j, k, flag = 0;

    name = (char *)malloc(MAX);
    address = (char *)malloc(MAX);
    phone = (char *)malloc(MAX);
    email = (char *)malloc(MAX);
    summary = (char *)malloc(MAX);
    skills = (char *)malloc(MAX);

    // Search for key-value pairs
    for (i = 0; i < MAX; i++)
    {
        if (resume[i] == ':')
        {
            flag = 1;
            k = i;
        }

        if (flag == 1)
        {
            switch (resume[k - 1])
            {
                case 'N':
                    name[j] = resume[i + 1];
                    j++;
                    break;
                case 'A':
                    address[j] = resume[i + 1];
                    j++;
                    break;
                case 'P':
                    phone[j] = resume[i + 1];
                    j++;
                    break;
                case 'E':
                    email[j] = resume[i + 1];
                    j++;
                    break;
                case 'S':
                    summary[j] = resume[i + 1];
                    j++;
                    break;
                case 'K':
                    skills[k] = resume[i + 1];
                    k++;
                    j++;
                    break;
            }
        }
    }

    // Print extracted data
    printf("Name: %s\n", name);
    printf("Address: %s\n", address);
    printf("Phone: %s\n", phone);
    printf("Email: %s\n", email);
    printf("Summary: %s\n", summary);
    printf("Skills: %s\n", skills);

    free(name);
    free(address);
    free(phone);
    free(email);
    free(summary);
    free(skills);
}

int main()
{
    char resume[] = "Name: Romeo\nAddress: 123 Main St.\nPhone: (123) 456-7890\nEmail: romeo@gmail.com\nSummary: Romeo is a passionate and ambitious young man.\nSkills: Programming, Writing, Problem-solving";

    parse_resume(resume);

    return 0;
}