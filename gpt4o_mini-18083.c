//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CV_LENGTH 2048
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_HISTORIES 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
    char work_history[MAX_HISTORIES][MAX_NAME_LENGTH];
    int history_count;
} CV;

void parse_cv(const char *cv_text, CV *parsed_cv) {
    char *line;
    char *cv_copy = strdup(cv_text);
    line = strtok(cv_copy, "\n");
    
    while (line != NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(parsed_cv->name, line + 5, MAX_NAME_LENGTH);
        } else if (strncmp(line, "Email:", 6) == 0) {
            strncpy(parsed_cv->email, line + 6, MAX_EMAIL_LENGTH);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            strncpy(parsed_cv->phone, line + 6, MAX_PHONE_LENGTH);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char *skill = strtok(line + 7, ",");
            while (skill != NULL && parsed_cv->skill_count < MAX_SKILLS) {
                strncpy(parsed_cv->skills[parsed_cv->skill_count], skill, MAX_NAME_LENGTH);
                parsed_cv->skill_count++;
                skill = strtok(NULL, ",");
            }
        } else if (strncmp(line, "Work History:", 13) == 0) {
            char *history = strtok(line + 13, ",");
            while (history != NULL && parsed_cv->history_count < MAX_HISTORIES) {
                strncpy(parsed_cv->work_history[parsed_cv->history_count], history, MAX_NAME_LENGTH);
                parsed_cv->history_count++;
                history = strtok(NULL, ",");
            }
        }
        line = strtok(NULL, "\n");
    }
    free(cv_copy);
}

void print_cv(const CV *cv) {
    printf("Parsed CV Information:\n");
    printf("Name: %s\n", cv->name);
    printf("Email: %s\n", cv->email);
    printf("Phone: %s\n", cv->phone);
    
    printf("Skills: ");
    for (int i = 0; i < cv->skill_count; i++) {
        printf("%s", cv->skills[i]);
        if (i < cv->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");

    printf("Work History: ");
    for (int i = 0; i < cv->history_count; i++) {
        printf("%s", cv->work_history[i]);
        if (i < cv->history_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int main() {
    const char *cv_text = 
        "Name: John Doe\n"
        "Email: johndoe@example.com\n"
        "Phone: +1234567890\n"
        "Skills: C programming, Linux, Git, Communication\n"
        "Work History: Software Developer, Systems Analyst, Team Leader\n";

    CV my_cv;
    my_cv.skill_count = 0;
    my_cv.history_count = 0;

    parse_cv(cv_text, &my_cv);
    print_cv(&my_cv);

    return 0;
}