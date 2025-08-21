//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the resume data structure
typedef struct resume {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *experience;
  char *education;
} resume;

// Parse a resume from a text file
resume *parse_resume(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return NULL;
  }

  // Allocate memory for the resume
  resume *r = malloc(sizeof(resume));
  if (r == NULL) {
    fclose(file);
    return NULL;
  }

  // Read the name from the file
  char buffer[1024];
  if (fgets(buffer, sizeof(buffer), file) == NULL) {
    free(r);
    fclose(file);
    return NULL;
  }
  r->name = strdup(buffer);

  // Read the email from the file
  if (fgets(buffer, sizeof(buffer), file) == NULL) {
    free(r->name);
    free(r);
    fclose(file);
    return NULL;
  }
  r->email = strdup(buffer);

  // Read the phone number from the file
  if (fgets(buffer, sizeof(buffer), file) == NULL) {
    free(r->name);
    free(r->email);
    free(r);
    fclose(file);
    return NULL;
  }
  r->phone = strdup(buffer);

  // Read the skills from the file
  if (fgets(buffer, sizeof(buffer), file) == NULL) {
    free(r->name);
    free(r->email);
    free(r->phone);
    free(r);
    fclose(file);
    return NULL;
  }
  r->skills = strdup(buffer);

  // Read the experience from the file
  if (fgets(buffer, sizeof(buffer), file) == NULL) {
    free(r->name);
    free(r->email);
    free(r->phone);
    free(r->skills);
    free(r);
    fclose(file);
    return NULL;
  }
  r->experience = strdup(buffer);

  // Read the education from the file
  if (fgets(buffer, sizeof(buffer), file) == NULL) {
    free(r->name);
    free(r->email);
    free(r->phone);
    free(r->skills);
    free(r->experience);
    free(r);
    fclose(file);
    return NULL;
  }
  r->education = strdup(buffer);

  // Close the file
  fclose(file);

  // Return the resume
  return r;
}

// Print a resume
void print_resume(resume *r) {
  // Print the name
  printf("Name: %s", r->name);

  // Print the email
  printf("Email: %s", r->email);

  // Print the phone number
  printf("Phone: %s", r->phone);

  // Print the skills
  printf("Skills: %s", r->skills);

  // Print the experience
  printf("Experience: %s", r->experience);

  // Print the education
  printf("Education: %s", r->education);
}

// Free the memory allocated for a resume
void free_resume(resume *r) {
  // Free the name
  free(r->name);

  // Free the email
  free(r->email);

  // Free the phone number
  free(r->phone);

  // Free the skills
  free(r->skills);

  // Free the experience
  free(r->experience);

  // Free the education
  free(r->education);

  // Free the resume
  free(r);
}

// Main function
int main(int argc, char **argv) {
  // Check if a filename was specified
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Parse the resume
  resume *r = parse_resume(argv[1]);
  if (r == NULL) {
    printf("Error: Could not parse resume\n");
    return 1;
  }

  // Print the resume
  print_resume(r);

  // Free the memory allocated for the resume
  free_resume(r);

  return 0;
}