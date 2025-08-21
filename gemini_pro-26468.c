//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  char *email;
  char *phone;
  char *skills;
  char *experience;
} resume;

int main() {
  // Create an array of resumes.
  resume resumes[] = {
    { "John Doe", "john.doe@example.com", "555-123-4567", "C++, Java, Python", "Software Engineer at Example Corp." },
    { "Jane Smith", "jane.smith@example.com", "555-234-5678", "HTML, CSS, JavaScript", "Web Developer at Example Corp." },
    { "Bob Jones", "bob.jones@example.com", "555-345-6789", "C#, Visual Basic, SQL Server", "Database Administrator at Example Corp." },
  };

  // Get the number of resumes.
  int num_resumes = sizeof(resumes) / sizeof(resume);

  // Create a function to parse a resume.
  int parse_resume(resume *r) {
    // Get the resume's text.
    char *text = r->skills;

    // Tokenize the resume's text.
    char *tokens[100];
    int num_tokens = 0;
    char *token = strtok(text, " ,");
    while (token != NULL) {
      tokens[num_tokens++] = token;
      token = strtok(NULL, " ,");
    }

    // Find the skills in the resume's text.
    char *skills[100];
    int num_skills = 0;
    for (int i = 0; i < num_tokens; i++) {
      if (strcmp(tokens[i], "C++") == 0 || strcmp(tokens[i], "Java") == 0 || strcmp(tokens[i], "Python") == 0) {
        skills[num_skills++] = tokens[i];
      }
    }

    // Return the number of skills in the resume's text.
    return num_skills;
  }

  // Parse each resume.
  int num_skills[num_resumes];
  for (int i = 0; i < num_resumes; i++) {
    num_skills[i] = parse_resume(&resumes[i]);
  }

  // Print the number of skills for each resume.
  for (int i = 0; i < num_resumes; i++) {
    printf("%s: %d skills\n", resumes[i].name, num_skills[i]);
  }

  return 0;
}