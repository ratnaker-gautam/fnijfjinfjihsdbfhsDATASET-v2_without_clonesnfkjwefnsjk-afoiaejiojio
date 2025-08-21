//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 20
#define MAX_JOB_LEN 100
#define MAX_DEGREE_LEN 50
#define MAX_CITY_LEN 20
#define MAX_STATE_LEN 2
#define MAX_SKILL_LEN 100

struct resume {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    char job[MAX_JOB_LEN];
    char degree[MAX_DEGREE_LEN];
    char city[MAX_CITY_LEN];
    char state[MAX_STATE_LEN];
    char skills[MAX_SKILL_LEN];
};

int main() {
    char resume_str[] = "John Doe\njohn.doe@example.com\n123-456-7890\nSoftware Engineer\nBachelor of Science in Computer Science\nSan Francisco, CA\nCalifornia\nPython, Java, C++\n";

    struct resume* resume = (struct resume*)malloc(sizeof(struct resume));
    char* token = strtok(resume_str, "\n");

    while (token!= NULL) {
        switch (strncmp(token, "name", 4)) {
            case 0:
                strncpy(resume->name, token + 5, MAX_NAME_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 1:
                strncpy(resume->email, token + 6, MAX_EMAIL_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 2:
                strncpy(resume->phone, token + 6, MAX_PHONE_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 3:
                strncpy(resume->job, token + 6, MAX_JOB_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 4:
                strncpy(resume->degree, token + 6, MAX_DEGREE_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 5:
                strncpy(resume->city, token + 6, MAX_CITY_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 6:
                strncpy(resume->state, token + 6, MAX_STATE_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            case 7:
                strncpy(resume->skills, token + 6, MAX_SKILL_LEN - 1);
                token = strtok(NULL, "\n");
                break;
            default:
                printf("Invalid token found: %s\n", token);
                break;
        }
    }

    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Job: %s\n", resume->job);
    printf("Degree: %s\n", resume->degree);
    printf("City: %s\n", resume->city);
    printf("State: %s\n", resume->state);
    printf("Skills: %s\n", resume->skills);

    free(resume);
    return 0;
}