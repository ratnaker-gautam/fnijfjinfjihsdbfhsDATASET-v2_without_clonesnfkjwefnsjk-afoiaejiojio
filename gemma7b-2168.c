//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void parse_resume(char **resume)
{
  char **sections = NULL;
  char **sub_sections = NULL;
  int sections_count = 0;
  int sub_sections_count = 0;

  // Allocate memory for sections and sub-sections
  sections = (char **)malloc(MAX * sizeof(char *));
  sub_sections = (char **)malloc(MAX * sizeof(char *));

  // Scan the resume for sections and sub-sections
  char *section_start = strstr(*resume, "Section:");
  while (section_start)
  {
    char *section_name = strpbrk(section_start, "\n");
    sections[sections_count++] = strdup(section_name);

    char *sub_section_start = strstr(section_start, "Sub-Section:");
    while (sub_section_start)
    {
      char *sub_section_name = strpbrk(sub_section_start, "\n");
      sub_sections[sub_sections_count++] = strdup(sub_section_name);

      sub_section_start = strstr(sub_section_start, "Sub-Section:");
    }

    section_start = strstr(section_start, "Section:");
  }

  // Print the sections and sub-sections
  for (int i = 0; sections[i] != NULL; i++)
  {
    printf("Section: %s\n", sections[i]);

    for (int j = 0; sub_sections[j] != NULL; j++)
    {
      printf("Sub-Section: %s\n", sub_sections[j]);
    }

    printf("\n");
  }

  // Free the memory allocated for sections and sub-sections
  free(sections);
  free(sub_sections);
}

int main()
{
  char *resume = "John Doe\n\nSection: Personal Information\nSub-Section: Contact Information\nEmail: john.doe@gmail.com\nPhone Number: (555) 123-4567\n\nSection: Education\nSub-Section: Bachelor's Degree\nDegree: Bachelor of Arts in English\nUniversity: University of California, Berkeley\nGraduation Year: 2020\n";

  parse_resume(&resume);

  return 0;
}