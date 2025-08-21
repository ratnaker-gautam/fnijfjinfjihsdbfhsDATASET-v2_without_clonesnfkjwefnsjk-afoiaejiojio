//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_RESUME_LENGTH 1024

typedef struct {
  char* name;
  char* email;
  char* phone;
  char* skills;
  char* experience;
  char* education;
} Resume;

void parse_resume(char* resume_text, Resume* resume) {
  char* line = strtok(resume_text, "\n");
  while (line != NULL) {
    if (strstr(line, "Name:") != NULL) {
      resume->name = strtok(NULL, "\n");
    } else if (strstr(line, "Email:") != NULL) {
      resume->email = strtok(NULL, "\n");
    } else if (strstr(line, "Phone:") != NULL) {
      resume->phone = strtok(NULL, "\n");
    } else if (strstr(line, "Skills:") != NULL) {
      resume->skills = strtok(NULL, "\n");
    } else if (strstr(line, "Experience:") != NULL) {
      resume->experience = strtok(NULL, "\n");
    } else if (strstr(line, "Education:") != NULL) {
      resume->education = strtok(NULL, "\n");
    }
    line = strtok(NULL, "\n");
  }
}

int main() {
  char resume_text[MAX_RESUME_LENGTH];
  Resume resume;

  printf("Enter resume text: ");
  fgets(resume_text, MAX_RESUME_LENGTH, stdin);

  parse_resume(resume_text, &resume);

  printf("Name: %s\n", resume.name);
  printf("Email: %s\n", resume.email);
  printf("Phone: %s\n", resume.phone);
  printf("Skills: %s\n", resume.skills);
  printf("Experience: %s\n", resume.experience);
  printf("Education: %s\n", resume.education);

  return 0;
}