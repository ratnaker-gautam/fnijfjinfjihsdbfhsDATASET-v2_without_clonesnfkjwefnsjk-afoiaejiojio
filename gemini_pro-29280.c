//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the resume structure
typedef struct resume {
  char *name;
  char *email;
  char *phone;
  char *address;
  char *skills;
  char *experience;
  char *education;
} resume;

// Define the parser function
resume *parse_resume(char *filename) {
  // Open the file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return NULL;
  }

  // Allocate memory for the resume
  resume *res = malloc(sizeof(resume));
  if (res == NULL) {
    fclose(file);
    return NULL;
  }

  // Parse the file
  char line[1024];
  while (fgets(line, sizeof(line), file)) {
    // Parse the name
    if (strstr(line, "Name:")) {
      res->name = strdup(strtok(line, ":"));
    }

    // Parse the email
    else if (strstr(line, "Email:")) {
      res->email = strdup(strtok(line, ":"));
    }

    // Parse the phone
    else if (strstr(line, "Phone:")) {
      res->phone = strdup(strtok(line, ":"));
    }

    // Parse the address
    else if (strstr(line, "Address:")) {
      res->address = strdup(strtok(line, ":"));
    }

    // Parse the skills
    else if (strstr(line, "Skills:")) {
      res->skills = strdup(strtok(line, ":"));
    }

    // Parse the experience
    else if (strstr(line, "Experience:")) {
      res->experience = strdup(strtok(line, ":"));
    }

    // Parse the education
    else if (strstr(line, "Education:")) {
      res->education = strdup(strtok(line, ":"));
    }
  }

  // Close the file
  fclose(file);

  // Return the resume
  return res;
}

// Define the print_resume function
void print_resume(resume *res) {
  // Print the resume
  printf("Name: %s\n", res->name);
  printf("Email: %s\n", res->email);
  printf("Phone: %s\n", res->phone);
  printf("Address: %s\n", res->address);
  printf("Skills: %s\n", res->skills);
  printf("Experience: %s\n", res->experience);
  printf("Education: %s\n", res->education);
}

// Define the main function
int main(int argc, char **argv) {
  // Parse the resume
  resume *res = parse_resume(argv[1]);
  if (res == NULL) {
    printf("Error parsing resume\n");
    return 1;
  }

  // Print the resume
  print_resume(res);

  // Free the resume
  free(res->name);
  free(res->email);
  free(res->phone);
  free(res->address);
  free(res->skills);
  free(res->experience);
  free(res->education);
  free(res);

  return 0;
}