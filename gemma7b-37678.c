//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_resume(char *resume_text)
{
  char **sections = NULL;
  char *section_name = NULL;
  char *section_data = NULL;
  int sections_count = 0;

  // Allocate memory for sections
  sections = malloc(10 * sizeof(char *));

  // Identify sections and allocate memory for each section
  section_name = strtok(resume_text, ":");
  while (section_name)
  {
    sections[sections_count] = malloc(20 * sizeof(char));
    strcpy(sections[sections_count], section_name);
    sections_count++;

    section_name = strtok(NULL, ":");
  }

  // Print each section
  for (int i = 0; i < sections_count; i++)
  {
    printf("%s\n", sections[i]);
  }

  // Free memory
  for (int i = 0; i < sections_count; i++)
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
                        "\n"
                        "Summary\n"
                        "Highly motivated and experienced professional with a strong background in software engineering.\n"
                        "\n"
                        "Skills\n"
                        "Java, C++, Python, SQL, NoSQL\n";

  parse_resume(resume_text);

  return 0;
}