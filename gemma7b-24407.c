//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void parse_resume(char *resume)
{
    char **sections = NULL;
    char *section_start = NULL;
    char *section_end = NULL;
    int num_sections = 0;

    // Allocate memory for the sections array
    sections = malloc(10 * sizeof(char *));

    // Iterate over the resume and find the sections
    section_start = strtok(resume, ":");
    while (section_start)
    {
        section_end = strstr(section_start, ":");
        sections[num_sections] = malloc(section_end - section_start + 1);
        memcpy(sections[num_sections], section_start, section_end - section_start);
        sections[num_sections++][section_end - section_start] = '\0';
        section_start = strstr(section_end, ":") + 1;
    }

    // Print the sections
    for (int i = 0; i < num_sections; i++)
    {
        printf("%s\n", sections[i]);
    }

    // Free the memory
    for (int i = 0; i < num_sections; i++)
    {
        free(sections[i]);
    }
    free(sections);
}

int main()
{
    char resume[] = "Jane Doe:\n"
                     "123 Main St.\n"
                     "New York, NY 10001\n"
                     "Phone: (123) 456-7890\n"
                     "Email: jane.doe@example.com\n"
                     "Summary:\n"
                     "Highly motivated and experienced professional with a strong background in the technology industry."
                     "\n"
                     "Skills:\n"
                     "Java, C++, Python, SQL, NoSQL, Hadoop, Spark\n"
                     "Experience:\n"
                     "Software Engineer, Google, New York, NY, 2018-2022\n"
                     "Junior Software Engineer, Amazon, New York, NY, 2016-2018\n";

    parse_resume(resume);

    return 0;
}