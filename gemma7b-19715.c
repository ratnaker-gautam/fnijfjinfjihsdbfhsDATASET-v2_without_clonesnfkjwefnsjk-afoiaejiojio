//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <string.h>

#define MAX 100

void parse_resume(char *resume_text)
{
    char **sections = malloc(MAX * sizeof(char *));
    int num_sections = 0;

    // Scan for section headers
    char *section_header = strtok(resume_text, ":");
    while (section_header)
    {
        sections[num_sections++] = malloc(MAX * sizeof(char));
        strcpy(sections[num_sections - 1], section_header);

        // Extract section content
        char *section_content = strtok(NULL, ":");
        while (section_content)
        {
            strcat(sections[num_sections - 1], section_content);
            section_content = strtok(NULL, ":");
        }
        section_header = strtok(NULL, ":");
    }

    // Print sections
    for (int i = 0; i < num_sections; i++)
    {
        printf("%s\n", sections[i]);
    }

    // Free memory
    for (int i = 0; i < num_sections; i++)
    {
        free(sections[i]);
    }
    free(sections);
}

int main()
{
    char resume_text[] = "John Doe\n"
                        "123 Main St.\n"
                        "New York, NY 10001\n"
                        "Phone: (123) 456-7890\n"
                        "Email: john.doe@example.com\n"
                        "\n"
                        "Summary:\n"
                        "Highly motivated and experienced professional with a strong background in software engineering.\n"
                        "\n"
                        "Skills:\n"
                        "Java, Python, C++, SQL, NoSQL\n"
                        "\n"
                        "Experience:\n"
                        "Software Engineer, Google Inc., Mountain View, CA, 2016-2020\n"
                        "Designed and implemented software systems for a variety of clients.\n"
                        "\n"
                        "Junior Software Engineer, ACME Corp., New York, NY, 2014-2016\n"
                        "Assisted in the design and implementation of software systems.\n";

    parse_resume(resume_text);

    return 0;
}