//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
// C Resume Parsing System
// Written in C
// Artistic Style

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structures
typedef struct {
  char name[50];
  char email[50];
  char phone[15];
  char address[100];
  char education[50];
  char experience[50];
  char skills[100];
} Resume;

// Functions
void parse_resume(Resume *resume, char *input) {
  char *token = strtok(input, " ");
  while (token != NULL) {
    if (strcmp(token, "Name:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->name, token);
    } else if (strcmp(token, "Email:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->email, token);
    } else if (strcmp(token, "Phone:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->phone, token);
    } else if (strcmp(token, "Address:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->address, token);
    } else if (strcmp(token, "Education:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->education, token);
    } else if (strcmp(token, "Experience:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->experience, token);
    } else if (strcmp(token, "Skills:") == 0) {
      token = strtok(NULL, " ");
      strcpy(resume->skills, token);
    }
    token = strtok(NULL, " ");
  }
}

void print_resume(Resume *resume) {
  printf("Name: %s\n", resume->name);
  printf("Email: %s\n", resume->email);
  printf("Phone: %s\n", resume->phone);
  printf("Address: %s\n", resume->address);
  printf("Education: %s\n", resume->education);
  printf("Experience: %s\n", resume->experience);
  printf("Skills: %s\n", resume->skills);
}

int main() {
  Resume resume;
  char input[1000];

  printf("Enter resume: ");
  fgets(input, sizeof(input), stdin);

  parse_resume(&resume, input);
  print_resume(&resume);

  return 0;
}