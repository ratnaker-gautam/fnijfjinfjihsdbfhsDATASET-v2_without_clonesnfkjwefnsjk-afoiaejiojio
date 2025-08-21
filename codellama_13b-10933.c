//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: decentralized
// Decentralized Resume Parsing System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to store resume information
typedef struct {
  char name[50];
  char email[50];
  char phone[20];
  char summary[100];
  char education[100];
  char experience[100];
  char skills[50];
} Resume;

// Function to parse resume information from a file
void parseResume(char *filename, Resume *resume) {
  // Open file for reading
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error opening file %s\n", filename);
    return;
  }

  // Read lines from file
  char line[100];
  while (fgets(line, 100, file) != NULL) {
    // Parse name
    if (strstr(line, "Name:") != NULL) {
      sscanf(line, "%*s %s", resume->name);
    }

    // Parse email
    if (strstr(line, "Email:") != NULL) {
      sscanf(line, "%*s %s", resume->email);
    }

    // Parse phone number
    if (strstr(line, "Phone:") != NULL) {
      sscanf(line, "%*s %s", resume->phone);
    }

    // Parse summary
    if (strstr(line, "Summary:") != NULL) {
      sscanf(line, "%*s %s", resume->summary);
    }

    // Parse education
    if (strstr(line, "Education:") != NULL) {
      sscanf(line, "%*s %s", resume->education);
    }

    // Parse experience
    if (strstr(line, "Experience:") != NULL) {
      sscanf(line, "%*s %s", resume->experience);
    }

    // Parse skills
    if (strstr(line, "Skills:") != NULL) {
      sscanf(line, "%*s %s", resume->skills);
    }
  }

  // Close file
  fclose(file);
}

// Function to print resume information
void printResume(Resume *resume) {
  printf("Name: %s\n", resume->name);
  printf("Email: %s\n", resume->email);
  printf("Phone: %s\n", resume->phone);
  printf("Summary: %s\n", resume->summary);
  printf("Education: %s\n", resume->education);
  printf("Experience: %s\n", resume->experience);
  printf("Skills: %s\n", resume->skills);
}

// Main function
int main() {
  // Declare resume structure
  Resume resume;

  // Parse resume file
  parseResume("resume.txt", &resume);

  // Print resume information
  printResume(&resume);

  return 0;
}