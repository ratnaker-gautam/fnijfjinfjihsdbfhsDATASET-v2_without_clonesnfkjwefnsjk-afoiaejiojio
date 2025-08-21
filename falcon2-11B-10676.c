//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

void parseResume(const char *filename);

int main()
{
    const char *filename = "resume.txt";
    
    parseResume(filename);
    
    return 0;
}

void parseResume(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    
    if (fp == NULL)
    {
        printf("Error opening file\n");
        return;
    }
    
    char name[100];
    char address[100];
    char edu[100];
    char exp[100];
    char skills[100];
    
    while (!feof(fp))
    {
        char line[100];
        fgets(line, sizeof(line), fp);
        
        if (strstr(line, "Name:")!= NULL)
        {
            fgets(name, sizeof(name), fp);
            name[strcspn(name, "\n")] = '\0';
            printf("Name: %s\n", name);
        }
        else if (strstr(line, "Address:")!= NULL)
        {
            fgets(address, sizeof(address), fp);
            address[strcspn(address, "\n")] = '\0';
            printf("Address: %s\n", address);
        }
        else if (strstr(line, "Education:")!= NULL)
        {
            fgets(edu, sizeof(edu), fp);
            edu[strcspn(edu, "\n")] = '\0';
            printf("Education: %s\n", edu);
        }
        else if (strstr(line, "Experience:")!= NULL)
        {
            fgets(exp, sizeof(exp), fp);
            exp[strcspn(exp, "\n")] = '\0';
            printf("Experience: %s\n", exp);
        }
        else if (strstr(line, "Skills:")!= NULL)
        {
            fgets(skills, sizeof(skills), fp);
            skills[strcspn(skills, "\n")] = '\0';
            printf("Skills: %s\n", skills);
        }
    }
    
    fclose(fp);
}