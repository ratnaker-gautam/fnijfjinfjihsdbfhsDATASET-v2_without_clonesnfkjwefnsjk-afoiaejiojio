//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    struct Resume* next;
} Resume;

Resume* parseResume(char* filename)
{
    FILE* file = fopen(filename, "r");
    if (!file)
    {
        return NULL;
    }

    Resume* head = NULL;
    Resume* current = NULL;

    char line[MAX_NAME_LENGTH];
    while (fgets(line, MAX_NAME_LENGTH, file) != NULL)
    {
        char* name = strchr(line, ':');
        char* email = strchr(line, '@');
        char* phone = strstr(line, "phone:");

        if (name && email && phone)
        {
            current = malloc(sizeof(Resume));
            current->name[0] = '\0';
            strcpy(current->name, name + 1);

            current->email[0] = '\0';
            strcpy(current->email, email);

            current->phone[0] = '\0';
            strcpy(current->phone, phone + 6);

            if (head)
            {
                current->next = head;
            }
            head = current;
        }
    }

    fclose(file);

    return head;
}

int main()
{
    Resume* resume = parseResume("resume.txt");

    if (resume)
    {
        printf("Name: %s\n", resume->name);
        printf("Email: %s\n", resume->email);
        printf("Phone: %s\n", resume->phone);
    }

    return 0;
}