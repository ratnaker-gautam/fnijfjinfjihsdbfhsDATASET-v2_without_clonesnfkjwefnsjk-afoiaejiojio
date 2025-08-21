//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct ResumeEntry
{
    char name[MAX_NAME_LENGTH];
    int age;
    float salary;
    struct ResumeEntry* next;
} ResumeEntry;

void parseResume(char* resumeText)
{
    ResumeEntry* head = NULL;
    char* linePtr = resumeText;

    while (linePtr)
    {
        char* name = strstr(linePtr, "Name:");
        char* ageStr = strstr(linePtr, "Age:");
        char* salaryStr = strstr(linePtr, "Salary:");

        if (name && ageStr && salaryStr)
        {
            int age = atoi(ageStr);
            float salary = atof(salaryStr);

            ResumeEntry* newEntry = malloc(sizeof(ResumeEntry));
            newEntry->name[0] = '\0';
            strncpy(newEntry->name, name, MAX_NAME_LENGTH - 1);
            newEntry->age = age;
            newEntry->salary = salary;
            newEntry->next = head;
            head = newEntry;
        }

        linePtr = strstr(linePtr, "\n") ? strstr(linePtr, "\n") + 1 : NULL;
    }

    // Print the parsed resume entries
    ResumeEntry* currentEntry = head;
    while (currentEntry)
    {
        printf("Name: %s, Age: %d, Salary: %.2f\n", currentEntry->name, currentEntry->age, currentEntry->salary);
        currentEntry = currentEntry->next;
    }
}

int main()
{
    parseResume("resume.txt");

    return 0;
}