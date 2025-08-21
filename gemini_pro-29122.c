//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a resume
#define MAX_RESUME_SIZE 10000

// Define the resume keywords
char *keywords[] = {"name", "email", "phone", "skills", "experience", "education"};

// Define the resume sections
char *sections[] = {"contact", "skills", "experience", "education"};

// Parse the resume and extract the data
void parse_resume(char *resume, char **data) {
  // Initialize the data array
  for (int i = 0; i < 4; i++) {
    data[i] = NULL;
  }

  // Tokenize the resume
  char *tokens[100];
  int num_tokens = 0;
  char *token = strtok(resume, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  // Find the keywords in the resume
  for (int i = 0; i < num_tokens; i++) {
    for (int j = 0; j < 6; j++) {
      if (strcmp(tokens[i], keywords[j]) == 0) {
        // Found a keyword, extract the data
        char *start = tokens[i + 1];
        char *end = strchr(start, '\n');
        if (end == NULL) {
          end = start + strlen(start);
        }
        data[j] = strndup(start, end - start);
      }
    }
  }
}

// Print the resume data
void print_resume(char **data) {
  // Print the contact information
  printf("Name: %s\n", data[0]);
  printf("Email: %s\n", data[1]);
  printf("Phone: %s\n", data[2]);

  // Print the skills
  printf("Skills:\n");
  char *skills = strtok(data[3], ",");
  while (skills != NULL) {
    printf("- %s\n", skills);
    skills = strtok(NULL, ",");
  }

  // Print the experience
  printf("Experience:\n");
  char *experience = strtok(data[4], "\n");
  while (experience != NULL) {
    printf("- %s\n", experience);
    experience = strtok(NULL, "\n");
  }

  // Print the education
  printf("Education:\n");
  char *education = strtok(data[5], "\n");
  while (education != NULL) {
    printf("- %s\n", education);
    education = strtok(NULL, "\n");
  }
}

int main() {
  // Get the resume from the user
  char resume[MAX_RESUME_SIZE];
  printf("Enter your resume:\n");
  fgets(resume, MAX_RESUME_SIZE, stdin);

  // Parse the resume
  char *data[4];
  parse_resume(resume, data);

  // Print the resume data
  print_resume(data);

  // Free the memory allocated for the data
  for (int i = 0; i < 4; i++) {
    free(data[i]);
  }

  return 0;
}