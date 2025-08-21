//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a resume
typedef struct resume {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *experience;
  char *education;
} resume;

// Parse a resume from a file
resume *parse_resume(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return NULL;
  }

  // Create a new resume
  resume *resume = malloc(sizeof(resume));
  if (resume == NULL) {
    fclose(file);
    return NULL;
  }

  // Read the resume data
  char line[1024];
  while (fgets(line, 1024, file)) {
    // Parse the line
    char *key = strtok(line, ": ");
    char *value = strtok(NULL, "\n");
    if (key == NULL || value == NULL) {
      continue;
    }

    // Set the corresponding field in the resume
    if (strcmp(key, "Name") == 0) {
      resume->name = strdup(value);
    } else if (strcmp(key, "Email") == 0) {
      resume->email = strdup(value);
    } else if (strcmp(key, "Phone") == 0) {
      resume->phone = strdup(value);
    } else if (strcmp(key, "Skills") == 0) {
      resume->skills = strdup(value);
    } else if (strcmp(key, "Experience") == 0) {
      resume->experience = strdup(value);
    } else if (strcmp(key, "Education") == 0) {
      resume->education = strdup(value);
    }
  }

  // Close the file
  fclose(file);

  // Return the resume
  return resume;
}

// Print a resume
void print_resume(resume *resume) {
  // Print the resume data
  printf("Name: %s\n", resume->name);
  printf("Email: %s\n", resume->email);
  printf("Phone: %s\n", resume->phone);
  printf("Skills: %s\n", resume->skills);
  printf("Experience: %s\n", resume->experience);
  printf("Education: %s\n", resume->education);
}

// Free the memory allocated for a resume
void free_resume(resume *resume) {
  // Free the individual fields of the resume
  free(resume->name);
  free(resume->email);
  free(resume->phone);
  free(resume->skills);
  free(resume->experience);
  free(resume->education);

  // Free the resume itself
  free(resume);
}

// Main function
int main() {
  // Parse a resume from a file
  resume *resume = parse_resume("resume.txt");
  if (resume == NULL) {
    printf("Error parsing resume\n");
    return 1;
  }

  // Print the resume
  print_resume(resume);

  // Free the memory allocated for the resume
  free_resume(resume);

  return 0;
}