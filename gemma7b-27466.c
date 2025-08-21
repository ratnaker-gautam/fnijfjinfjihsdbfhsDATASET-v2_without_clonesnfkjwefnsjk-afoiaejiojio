//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <string.h>

void parse_resume(char *resume)
{
  char **sections = NULL;
  char **sub_sections = NULL;
  int num_sections = 0;
  int num_sub_sections = 0;

  // Allocate memory for sections and sub-sections
  sections = malloc(10 * sizeof(char *));
  sub_sections = malloc(20 * sizeof(char *));

  // Find the sections and sub-sections
  char *section_start = strstr(resume, "Section:");
  while (section_start)
  {
    char *section_name = section_start + 8;
    sections[num_sections++] = malloc(strlen(section_name) + 1);
    strcpy(sections[num_sections - 1], section_name);

    char *sub_section_start = strstr(section_start, "Sub-Section:");
    while (sub_section_start)
    {
      char *sub_section_name = sub_section_start + 12;
      sub_sections[num_sub_sections++] = malloc(strlen(sub_section_name) + 1);
      strcpy(sub_sections[num_sub_sections - 1], sub_section_name);
      sub_section_start = strstr(sub_section_start, "Sub-Section:");
    }

    section_start = strstr(section_start, "Section:");
  }

  // Print the sections and sub-sections
  for (int i = 0; i < num_sections; i++)
  {
    printf("Section: %s\n", sections[i]);
    for (int j = 0; j < num_sub_sections && sections[i] != NULL; j++)
    {
      printf("Sub-Section: %s\n", sub_sections[j]);
    }
  }

  // Free the memory
  for (int i = 0; i < num_sections; i++)
  {
    free(sections[i]);
  }
  free(sections);

  for (int i = 0; i < num_sub_sections; i++)
  {
    free(sub_sections[i]);
  }
  free(sub_sections);
}

int main()
{
  char resume[] = "Section: Personal Information\n"
    "Sub-Section: Name\n"
    "John Doe\n"
    "Sub-Section: Address\n"
    "123 Main St.\n"
    "New York, NY 10001\n"
    "Sub-Section: Phone Number\n"
    "(123) 456-7890\n"
    "Section: Education\n"
    "Sub-Section: Bachelor's Degree\n"
    "University of California, Berkeley\n"
    "Berkeley, CA 94720\n"
    "Sub-Section: Master's Degree\n"
    "University of Oxford\n"
    "Oxford, UK OX1 1AA";

  parse_resume(resume);

  return 0;
}