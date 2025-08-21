//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 512

typedef struct ResumeEntry {
  char name[MAX_NAME_LENGTH];
  char experience[MAX_EXPERIENCE_LENGTH];
  struct ResumeEntry* next;
} ResumeEntry;

void parseResume(char* resumeText) {
  ResumeEntry* head = NULL;
  char* name = NULL;
  char* experience = NULL;
  char* currentLine = resumeText;

  // Paranoia begins...

  while (currentLine) {
    // Check for the "Name:" keyword
    if (strstr(currentLine, "Name:") == currentLine) {
      name = strtok(currentLine, ":");
      name = strchr(name, '"') + 1;
    }

    // Check for the "Experience:" keyword
    if (strstr(currentLine, "Experience:") == currentLine) {
      experience = strtok(currentLine, ":");
      experience = strchr(experience, '"') + 1;
    }

    // If both name and experience are not null, create a new entry
    if (name && experience) {
      ResumeEntry* newEntry = malloc(sizeof(ResumeEntry));
      strcpy(newEntry->name, name);
      strcpy(newEntry->experience, experience);
      newEntry->next = head;
      head = newEntry;
    }

    // Move to the next line
    currentLine = strchr(currentLine, "\n") + 1;
  }

  // Now you have a linked list of resume entries...
  // Do something with it...
}

int main() {
  char* resumeText = "John Doe\n"
    "123 Main St.\n"
    "New York, NY 10001\n"
    "Phone: (123) 456-7890\n"
    "Email: john.doe@example.com\n"
    "Experience:\n"
    "Software Engineer, Google Inc., Mountain View, CA, 2010-2015\n"
    "Senior Engineer, Microsoft Corp., Redmond, WA, 2005-2010\n"
    "Junior Engineer, Intel Corp., Santa Clara, CA, 2000-2005\n";

  parseResume(resumeText);

  return 0;
}