//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <ctype.h>
  #include <assert.h>

  #define MAX_LINE_LEN 1024
  #define MAX_NAME_LEN 64
  #define MAX_JOB_TITLE_LEN 64
  #define MAX_EDUCATION_LEN 64
  #define MAX_SKILLS_LEN 128
  #define MAX_EXPERIENCE_LEN 128

  typedef struct {
    char name[MAX_NAME_LEN];
    char job_title[MAX_JOB_TITLE_LEN];
    char education[MAX_EDUCATION_LEN];
    char skills[MAX_SKILLS_LEN];
    char experience[MAX_EXPERIENCE_LEN];
  } Resume;

  int main() {
    Resume resume;
    char line[MAX_LINE_LEN];
    int line_num = 0;
    int name_found = 0;
    int job_title_found = 0;
    int education_found = 0;
    int skills_found = 0;
    int experience_found = 0;

    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
      line_num++;
      if (line_num == 1 && !name_found) {
        strncpy(resume.name, line, MAX_NAME_LEN - 1);
        name_found = 1;
      } else if (line_num == 2 && !job_title_found) {
        strncpy(resume.job_title, line, MAX_JOB_TITLE_LEN - 1);
        job_title_found = 1;
      } else if (line_num == 3 && !education_found) {
        strncpy(resume.education, line, MAX_EDUCATION_LEN - 1);
        education_found = 1;
      } else if (line_num == 4 && !skills_found) {
        strncpy(resume.skills, line, MAX_SKILLS_LEN - 1);
        skills_found = 1;
      } else if (line_num == 5 && !experience_found) {
        strncpy(resume.experience, line, MAX_EXPERIENCE_LEN - 1);
        experience_found = 1;
      } else {
        break;
      }
    }

    if (name_found && job_title_found && education_found && skills_found && experience_found) {
      printf("Name: %s\n", resume.name);
      printf("Job Title: %s\n", resume.job_title);
      printf("Education: %s\n", resume.education);
      printf("Skills: %s\n", resume.skills);
      printf("Experience: %s\n", resume.experience);
    } else {
      printf("Invalid resume format.\n");
    }

    return 0;
  }