//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds-style resume parsing system

// Define the resume structure
typedef struct resume {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *education;
  char *experience;
} resume;

// Parse the resume from a file
resume *parse_resume(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error opening file %s\n", filename);
    return NULL;
  }

  // Allocate memory for the resume
  resume *r = malloc(sizeof(resume));
  if (r == NULL) {
    fprintf(stderr, "Error allocating memory for resume\n");
    fclose(file);
    return NULL;
  }

  // Parse the resume
  char line[1024];
  while (fgets(line, sizeof(line), file) != NULL) {
    // Parse the name
    if (strncmp(line, "Name: ", 6) == 0) {
      r->name = strdup(line + 6);
    }

    // Parse the email
    else if (strncmp(line, "Email: ", 7) == 0) {
      r->email = strdup(line + 7);
    }

    // Parse the phone
    else if (strncmp(line, "Phone: ", 7) == 0) {
      r->phone = strdup(line + 7);
    }

    // Parse the skills
    else if (strncmp(line, "Skills: ", 8) == 0) {
      r->skills = strdup(line + 8);
    }

    // Parse the education
    else if (strncmp(line, "Education: ", 11) == 0) {
      r->education = strdup(line + 11);
    }

    // Parse the experience
    else if (strncmp(line, "Experience: ", 12) == 0) {
      r->experience = strdup(line + 12);
    }
  }

  // Close the file
  fclose(file);

  // Return the resume
  return r;
}

// Print the resume
void print_resume(resume *r) {
  // Print the name
  printf("Name: %s\n", r->name);

  // Print the email
  printf("Email: %s\n", r->email);

  // Print the phone
  printf("Phone: %s\n", r->phone);

  // Print the skills
  printf("Skills: %s\n", r->skills);

  // Print the education
  printf("Education: %s\n", r->education);

  // Print the experience
  printf("Experience: %s\n", r->experience);
}

// Free the resume
void free_resume(resume *r) {
  // Free the name
  free(r->name);

  // Free the email
  free(r->email);

  // Free the phone
  free(r->phone);

  // Free the skills
  free(r->skills);

  // Free the education
  free(r->education);

  // Free the experience
  free(r->experience);

  // Free the resume
  free(r);
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user specified a filename
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Parse the resume
  resume *r = parse_resume(argv[1]);
  if (r == NULL) {
    return 1;
  }

  // Print the resume
  print_resume(r);

  // Free the resume
  free_resume(r);

  return 0;
}