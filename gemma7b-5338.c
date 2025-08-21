//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text)
{
    char **sections = NULL;
    char *current_section = NULL;
    int section_count = 0;

    // Allocate memory for sections
    sections = malloc(10 * sizeof(char *));

    // Iterate over the resume text and identify sections
    char *line = strtok(resume_text, "\n");
    while (line)
    {
        // Check if the line is the start of a new section
        if (line[0] == 'H' && line[1] >= '1' && line[1] <= '6')
        {
            // Allocate memory for the section name
            current_section = malloc(20 * sizeof(char));

            // Store the section name
            strcpy(current_section, line);

            // Increment the section count
            section_count++;

            // Add the section to the sections array
            sections[section_count - 1] = current_section;
        }

        line = strtok(NULL, "\n");
    }

    // Print the sections
    for (int i = 0; i < section_count; i++)
    {
        printf("%s\n", sections[i]);
    }

    // Free the memory allocated for sections
    for (int i = 0; i < section_count; i++)
    {
        free(sections[i]);
    }

    free(sections);
}

int main()
{
    char *resume_text = "H2 Personal Information\n\n"
                           "John Doe\n"
                           "123 Main St.\n"
                           "New York, NY 10001\n\n"

                           "H3 Education\n\n"
                           "Stanford University\n"
                           "Stanford, CA\n"
                           "Bachelor of Arts in English\n\n"

                           "H3 Experience\n\n"
                           "Software Engineer\n"
                           "Google Inc.\n"
                           "Mountain View, CA\n"
                           "2017-2020\n"

                           "H3 Skills\n\n"
                           "Java\n"
                           "C++\n"
                           "Python\n";

    parse_resume(resume_text);

    return 0;
}