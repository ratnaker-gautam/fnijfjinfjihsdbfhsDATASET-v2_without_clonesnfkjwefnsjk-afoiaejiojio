//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CV_LENGTH 2048
#define MAX_SECTION_LENGTH 256
#define MAX_SKILLS 50
#define MAX_EXPERIENCES 50
#define MAX_EDUCATION 50

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[MAX_SKILLS][30];
    char experiences[MAX_EXPERIENCES][MAX_SECTION_LENGTH];
    char education[MAX_EDUCATION][MAX_SECTION_LENGTH];
    int skill_count;
    int experience_count;
    int education_count;
} CV;

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void parse_cv(const char *cv_data, CV *cv) {
    char *token;
    char *data_copy = strdup(cv_data);
    int index = 0;

    token = strtok(data_copy, "\n");
    while (token != NULL) {
        if (index == 0) {
            sscanf(token, "Name: %[^\n]", cv->name);
        } else if (index == 1) {
            sscanf(token, "Email: %[^\n]", cv->email);
        } else if (index == 2) {
            sscanf(token, "Phone: %[^\n]", cv->phone);
        } else if (index >= 3 && index < 3 + MAX_SKILLS) {
            sscanf(token, "Skill: %[^\n]", cv->skills[cv->skill_count++]);
        } else if (index >= 3 + MAX_SKILLS && index < 3 + MAX_SKILLS + MAX_EXPERIENCES) {
            sscanf(token, "Experience: %[^\n]", cv->experiences[cv->experience_count++]);
        } else if (index >= 3 + MAX_SKILLS + MAX_EXPERIENCES) {
            sscanf(token, "Education: %[^\n]", cv->education[cv->education_count++]);
        }
        token = strtok(NULL, "\n");
        index++;
    }
    free(data_copy);
}

void display_cv(const CV *cv) {
    printf("==== CV ====\n");
    printf("Name: %s\n", cv->name);
    printf("Email: %s\n", cv->email);
    printf("Phone: %s\n", cv->phone);
    printf("Skills:\n");
    for (int i = 0; i < cv->skill_count; ++i) {
        printf("  - %s\n", cv->skills[i]);
    }
    printf("Experience:\n");
    for (int i = 0; i < cv->experience_count; ++i) {
        printf("  - %s\n", cv->experiences[i]);
    }
    printf("Education:\n");
    for (int i = 0; i < cv->education_count; ++i) {
        printf("  - %s\n", cv->education[i]);
    }
    printf("============\n");
}

int main() {
    CV my_cv;
    memset(&my_cv, 0, sizeof(CV));

    const char *cv_data = 
        "Name: John Doe\n"
        "Email: johndoe@example.com\n"
        "Phone: +1234567890\n"
        "Skill: C Programming\n"
        "Skill: Python\n"
        "Skill: Data Analysis\n"
        "Experience: Software Engineer at TechCorp\n"
        "Experience: Data Scientist at DataMinds\n"
        "Education: BSc in Computer Science\n"
        "Education: MSc in Data Science\n";

    parse_cv(cv_data, &my_cv);
    display_cv(&my_cv);

    return 0;
}