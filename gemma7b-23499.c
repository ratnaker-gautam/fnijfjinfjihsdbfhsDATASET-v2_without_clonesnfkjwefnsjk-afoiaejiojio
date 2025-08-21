//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 1000

typedef struct knight_profile {
  char name[MAX_NAME_LENGTH];
  int experience;
  char title;
  struct knight_profile* next;
} knight_profile;

knight_profile* parse_resume(char* resume_text) {
  knight_profile* head = NULL;
  char* name = NULL;
  int experience = 0;
  char title = '\0';

  // Split the resume text into sections
  char* sections[] = {"Name:", "Experience:", "Title:"};
  int num_sections = 3;

  for (int i = 0; i < num_sections; i++) {
    char* section_start = strstr(resume_text, sections[i]);

    // Extract the name, experience, and title
    if (section_start) {
      name = strstr(section_start, ":");
      experience = atoi(strstr(section_start, "Years"));
      title = (char)toupper(strstr(section_start, "Title:")[-1]);
    }
  }

  // Create a new knight profile
  knight_profile* new_knight = malloc(sizeof(knight_profile));
  new_knight->name[0] = '\0';
  strcpy(new_knight->name, name);
  new_knight->experience = experience;
  new_knight->title = title;
  new_knight->next = head;
  head = new_knight;

  return head;
}

int main() {
  char resume_text[] = "Name: Sir Robin Hood\nExperience: 10 years\nTitle: Master of Robin Hood\n";

  knight_profile* head = parse_resume(resume_text);

  while (head) {
    printf("Name: %s\n", head->name);
    printf("Experience: %d years\n", head->experience);
    printf("Title: %c\n", head->title);
    printf("\n");

    head = head->next;
  }

  return 0;
}