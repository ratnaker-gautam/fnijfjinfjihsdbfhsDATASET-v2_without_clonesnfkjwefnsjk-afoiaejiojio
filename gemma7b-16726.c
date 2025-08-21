//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: detailed
#include <stdio.h>
#include <string.h>

#define MAX 100

void parse_resume(char **resume)
{
    int i, j, found = 0;
    char **sections = malloc(MAX * sizeof(char *));
    char **sub_sections = malloc(MAX * sizeof(char *));

    // Tokenize the resume
    char **tokens = strtok(*resume, " ");

    // Create sections
    for (i = 0; tokens[i] && !found; i++)
    {
        if (strcmp(tokens[i], "Summary") == 0)
        {
            sections[0] = malloc(MAX * sizeof(char));
            strcpy(sections[0], tokens[i + 1]);
            found = 1;
        }
    }

    // Create sub-sections
    for (i = 0; tokens[i] && found; i++)
    {
        if (strcmp(tokens[i], "Skills") == 0)
        {
            sub_sections[0] = malloc(MAX * sizeof(char));
            strcpy(sub_sections[0], tokens[i + 1]);
        }
    }

    // Print sections and sub-sections
    printf("Sections:\n");
    for (i = 0; sections[i] != NULL; i++)
    {
        printf("%s\n", sections[i]);
    }

    printf("Sub-sections:\n");
    for (i = 0; sub_sections[i] != NULL; i++)
    {
        printf("%s\n", sub_sections[i]);
    }

    // Free memory
    free(sections);
    free(sub_sections);
}

int main()
{
    char *resume = "John Doe\nSummary\nHighly motivated and experienced software engineer with a strong background in developing and maintaining complex systems.\nSkills\nJava, C++, Python, SQL, NoSQL";

    parse_resume(&resume);

    return 0;
}