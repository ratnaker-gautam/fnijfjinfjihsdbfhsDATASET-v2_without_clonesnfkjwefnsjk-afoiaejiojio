//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1024

struct resume_data {
    char name[50];
    char contact_info[100];
    char education[200];
    char work_experience[400];
};

void parse_resume(char *resume, struct resume_data *data) {
    char *name_start = strstr(resume, "Name:");
    char *contact_start = strstr(resume, "Contact Info:");
    char *edu_start = strstr(resume, "Education:");
    char *exp_start = strstr(resume, "Work Experience:");

    if (name_start) {
        strncpy(data->name, name_start + strlen("Name: "), sizeof(data->name));
    }

    if (contact_start) {
        strncpy(data->contact_info, contact_start + strlen("Contact Info: "), sizeof(data->contact_info));
    }

    if (edu_start) {
        strncpy(data->education, edu_start + strlen("Education: "), sizeof(data->education));
    }

    if (exp_start) {
        strncpy(data->work_experience, exp_start + strlen("Work Experience: "), sizeof(data->work_experience));
    }
}

int main() {
    char resume[MAX_RESUME_LENGTH];
    struct resume_data data;

    printf("Enter your resume:\n");
    fgets(resume, MAX_RESUME_LENGTH, stdin);

    parse_resume(resume, &data);

    printf("Name: %s\n", data.name);
    printf("Contact Info: %s\n", data.contact_info);
    printf("Education: %s\n", data.education);
    printf("Work Experience: %s\n", data.work_experience);

    return 0;
}