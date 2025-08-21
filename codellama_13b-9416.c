//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: rigorous
// C Resume Parsing System
#include <stdio.h>
#include <string.h>

// Structure to store information about a resume
struct Resume {
  char name[256];
  char email[256];
  char phone[256];
  char address[256];
  char education[256];
  char experience[256];
  char skills[256];
};

// Function to read a resume file and store its information in a Resume structure
void readResume(struct Resume *resume, char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error opening file %s\n", filename);
    return;
  }

  char line[256];
  while (fgets(line, sizeof(line), file) != NULL) {
    if (strstr(line, "Name:") != NULL) {
      strcpy(resume->name, line + 5);
    } else if (strstr(line, "Email:") != NULL) {
      strcpy(resume->email, line + 6);
    } else if (strstr(line, "Phone:") != NULL) {
      strcpy(resume->phone, line + 6);
    } else if (strstr(line, "Address:") != NULL) {
      strcpy(resume->address, line + 8);
    } else if (strstr(line, "Education:") != NULL) {
      strcpy(resume->education, line + 10);
    } else if (strstr(line, "Experience:") != NULL) {
      strcpy(resume->experience, line + 11);
    } else if (strstr(line, "Skills:") != NULL) {
      strcpy(resume->skills, line + 7);
    }
  }

  fclose(file);
}

// Function to print the information in a Resume structure
void printResume(struct Resume *resume) {
  printf("Name: %s\n", resume->name);
  printf("Email: %s\n", resume->email);
  printf("Phone: %s\n", resume->phone);
  printf("Address: %s\n", resume->address);
  printf("Education: %s\n", resume->education);
  printf("Experience: %s\n", resume->experience);
  printf("Skills: %s\n", resume->skills);
}

// Main function
int main(int argc, char **argv) {
  // Check if the correct number of arguments was passed
  if (argc != 2) {
    printf("Usage: %s <resume_file>\n", argv[0]);
    return 1;
  }

  // Create a Resume structure
  struct Resume resume;

  // Read the resume file and store its information in the Resume structure
  readResume(&resume, argv[1]);

  // Print the information in the Resume structure
  printResume(&resume);

  return 0;
}