//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

void parse_resume(char *resume_text) {
  char *key_words[] = {"Skills", "Experience", "Education", "Summary"};
  int i = 0;

  // Search for key words in the resume text
  for (i = 0; i < 4; i++) {
    if (strstr(resume_text, key_words[i]) != NULL) {
      printf("Key word: %s\n", key_words[i]);
    }
  }

  // Extract skills from the resume text
  char *skills = strstr(resume_text, "Skills:");
  if (skills) {
    skills = skills + 6; // Skip "Skills:" and space
    printf("Skills: %s\n", skills);
  }

  // Extract experience from the resume text
  char *experience = strstr(resume_text, "Experience:");
  if (experience) {
    experience = experience + 9; // Skip "Experience:" and space
    printf("Experience: %s\n", experience);
  }

  // Extract education from the resume text
  char *education = strstr(resume_text, "Education:");
  if (education) {
    education = education + 9; // Skip "Education:" and space
    printf("Education: %s\n", education);
  }

  // Extract summary from the resume text
  char *summary = strstr(resume_text, "Summary:");
  if (summary) {
    summary = summary + 8; // Skip "Summary:" and space
    printf("Summary: %s\n", summary);
  }
}

int main() {
  char resume_text[] = "Jane Doe\n123 Main St\nNew York, NY 10001\n(123) 456-7890\n\n**Skills:** Programming Languages, Data Structures, Algorithms\n\n**Experience:** Software Engineer, Google Inc., Mountain View, CA, 2018-2022\n\n**Education:** Master of Science in Computer Science, University of California, Berkeley, 2018\n\n**Summary:** Highly motivated and experienced software engineer with a strong background in software design and development.";

  parse_resume(resume_text);

  return 0;
}