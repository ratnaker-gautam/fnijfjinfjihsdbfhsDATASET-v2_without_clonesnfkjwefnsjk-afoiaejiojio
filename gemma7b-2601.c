//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parseResume(char **resume, int index) {
  if (resume[index] == '\0') {
    return;
  }

  if (resume[index] >= 'a' && resume[index] <= 'z') {
    // Extract name and other personal information
    char name[20];
    int i = index;
    while (resume[i] >= 'a' && resume[i] <= 'z') {
      name[i - index] = resume[i];
      i++;
    }
    name[i - index] = '\0';
    printf("Name: %s\n", name);
  } else if (resume[index] == ':') {
    // Extract skills
    char skills[20];
    int i = index + 1;
    while (resume[i] != ':') {
      skills[i - index - 1] = resume[i];
      i++;
    }
    skills[i - index - 1] = '\0';
    printf("Skills: %s\n", skills);
  } else if (resume[index] == '-') {
    // Extract experience
    char experience[20];
    int i = index + 1;
    while (resume[i] != '-') {
      experience[i - index - 1] = resume[i];
      i++;
    }
    experience[i - index - 1] = '\0';
    printf("Experience: %s\n", experience);
  }

  parseResume(resume, index + 1);
}

int main() {
  char resume[] = "John Doe\n"
                   "Software Engineer\n"
                   "New York, NY 10001\n"
                   "john.doe@example.com\n"
                   "\n"
                   "Skills: Java, Python, C++, SQL\n"
                   "\n"
                   "Experience:\n"
                   "Software Engineer, Google Inc., New York, NY\n"
                   "2018-2022\n"
                   "Designed and developed software applications for various clients.\n"
                   "\n"
                   "Junior Software Engineer, ACME Corp., New York, NY\n"
                   "2016-2018\n"
                   "Assisted in the development and implementation of software systems.\n";

  parseResume(resume, 0);

  return 0;
}