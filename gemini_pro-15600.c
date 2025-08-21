//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *education;
  char *experience;
} Resume;

int main() {
  // Initialize the resume database
  Resume resumes[5];
  for (int i = 0; i < 5; i++) {
    resumes[i].name = NULL;
    resumes[i].email = NULL;
    resumes[i].phone = NULL;
    resumes[i].skills = NULL;
    resumes[i].education = NULL;
    resumes[i].experience = NULL;
  }

  // Load the resumes from a file
  FILE *fp = fopen("resumes.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  char line[1024];
  int resume_index = 0;
  while (fgets(line, sizeof(line), fp)) {
    // Parse the line and store the data in the resume struct
    char *token = strtok(line, ",");
    while (token) {
      if (strcmp(token, "Name:") == 0) {
        resumes[resume_index].name = strdup(strtok(NULL, ","));
      } else if (strcmp(token, "Email:") == 0) {
        resumes[resume_index].email = strdup(strtok(NULL, ","));
      } else if (strcmp(token, "Phone:") == 0) {
        resumes[resume_index].phone = strdup(strtok(NULL, ","));
      } else if (strcmp(token, "Skills:") == 0) {
        resumes[resume_index].skills = strdup(strtok(NULL, ","));
      } else if (strcmp(token, "Education:") == 0) {
        resumes[resume_index].education = strdup(strtok(NULL, ","));
      } else if (strcmp(token, "Experience:") == 0) {
        resumes[resume_index].experience = strdup(strtok(NULL, ","));
      }
      token = strtok(NULL, ",");
    }
    resume_index++;
  }

  fclose(fp);

  // Print the resumes
  for (int i = 0; i < 5; i++) {
    printf("Resume %d:\n", i + 1);
    printf("Name: %s\n", resumes[i].name);
    printf("Email: %s\n", resumes[i].email);
    printf("Phone: %s\n", resumes[i].phone);
    printf("Skills: %s\n", resumes[i].skills);
    printf("Education: %s\n", resumes[i].education);
    printf("Experience: %s\n", resumes[i].experience);
    printf("\n");
  }

  // Free the memory allocated for the resumes
  for (int i = 0; i < 5; i++) {
    free(resumes[i].name);
    free(resumes[i].email);
    free(resumes[i].phone);
    free(resumes[i].skills);
    free(resumes[i].education);
    free(resumes[i].experience);
  }

  return 0;
}