//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

void parse_resume(char *resume_text)
{
  // Step 1: Detect the candidate's name
  char *name = strstr(resume_text, "Name:");
  if (name)
  {
    name += 5; // Skip "Name:" and extra spaces
    char name_buffer[MAX_NAME_LENGTH];
    strncpy(name_buffer, name, MAX_NAME_LENGTH - 1);
    name_buffer[MAX_NAME_LENGTH - 1] = '\0';

    // Step 2: Extract the candidate's experience
    char *experience = strstr(resume_text, "Experience:");
    if (experience)
    {
      experience += 9; // Skip "Experience:" and extra spaces
      char experience_buffer[MAX_EXPERIENCE_LENGTH];
      strncpy(experience_buffer, experience, MAX_EXPERIENCE_LENGTH - 1);
      experience_buffer[MAX_EXPERIENCE_LENGTH - 1] = '\0';

      // Step 3: Analyze the candidate's experience
      // (This part could be expanded to include various checks and validations)
      if (strcmp(experience_buffer, "Software Engineer") == 0)
      {
        printf("Congratulations, %s, you're a software engineer!\n", name_buffer);
      }
      else
      {
        printf("Sorry, %s, but you're not a software engineer.\n", name_buffer);
      }
    }
  }
}

int main()
{
  char resume_text[] = "John Doe\n"
    "123 Main St.\n"
    "New York, NY 10001\n"
    "Phone: (123) 456-7890\n"
    "Email: john.doe@example.com\n"
    "Experience:\n"
    "Software Engineer, ACM Corporation, New York, NY, 2010-2015\n"
    "Junior Engineer, XYZ Corporation, New York, NY, 2008-2010";

  parse_resume(resume_text);

  return 0;
}