//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_SKILLS_LEN 100
#define MAX_WORK_EXP_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN];
    int work_exp;
} Resume;

void parse_resume(char *resume_text, Resume *resume) {
    // Extract name
    char *name_start = strchr(resume_text, '[');
    if (name_start == NULL) {
        return;
    }
    name_start++;
    char *name_end = strchr(name_start, ']');
    if (name_end == NULL) {
        return;
    }
    int name_len = name_end - name_start;
    if (name_len > MAX_NAME_LEN) {
        return;
    }
    strncpy(resume->name, name_start, name_len);
    resume->name[name_len] = '\0';

    // Extract skills
    char *skills_start = strchr(resume_text, '{');
    if (skills_start == NULL) {
        return;
    }
    skills_start++;
    char *skills_end = strchr(skills_start, '}');
    if (skills_end == NULL) {
        return;
    }
    int skills_len = skills_end - skills_start;
    if (skills_len > MAX_SKILLS_LEN) {
        return;
    }
    strncpy(resume->skills, skills_start, skills_len);
    resume->skills[skills_len] = '\0';

    // Extract work experience
    char *work_exp_start = strchr(resume_text, '(');
    if (work_exp_start == NULL) {
        return;
    }
    work_exp_start++;
    char *work_exp_end = strchr(work_exp_start, ')');
    if (work_exp_end == NULL) {
        return;
    }
    int work_exp_len = work_exp_end - work_exp_start;
    if (work_exp_len > MAX_WORK_EXP_LEN) {
        return;
    }
    resume->work_exp = atoi(work_exp_start);
}

int main() {
    char resume_text[] = "[John Doe]{Java, C++, Python}{5 years}";
    Resume resume;
    parse_resume(resume_text, &resume);
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Work experience: %d\n", resume.work_exp);
    return 0;
}