//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to parse the resume string
void parseResume(char *resume)
{
    int i = 0, j = 0;
    char *token = NULL, *last = NULL;
    char *delimiters[] = {",", ";", "|", "\t"};
    char *newToken = NULL;

    // Loop through the resume string
    while (resume[i]!= '\0')
    {
        // Find the next delimiter
        for (j = 0; j < 4; j++)
        {
            if (resume[i] == delimiters[j])
            {
                // Found a delimiter, create a new token
                newToken = (char *)malloc(sizeof(char) * (i + 1));
                strncpy(newToken, resume + j, i - j);
                newToken[i - j] = '\0';
                token = newToken;
                last = newToken;
                i += j + 1;
                break;
            }
        }
    }

    // Print the parsed tokens
    printf("%s\n", token);
    free(token);
    free(last);
}

// Function to read the resume file
int readResumeFile(char *filename)
{
    FILE *fp;
    char line[1000];
    char *token;
    char *resume = NULL;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Failed to open file '%s' for reading.\n", filename);
        return -1;
    }

    resume = (char *)malloc(sizeof(char) * 1000);
    while (fgets(line, sizeof(line), fp)!= NULL)
    {
        token = strtok(line, " \t\n");
        while (token!= NULL)
        {
            strcat(resume, token);
            strcat(resume, " ");
            token = strtok(NULL, " \t\n");
        }
    }

    parseResume(resume);
    free(resume);
    fclose(fp);
    return 0;
}

int main()
{
    readResumeFile("resume.txt");
    return 0;
}