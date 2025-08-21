//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 100
#define MAX_RESUME_LEN 1000

typedef struct {
    char first_name[MAX_LINE_LEN];
    char last_name[MAX_LINE_LEN];
    char email[MAX_LINE_LEN];
    char phone[MAX_LINE_LEN];
} resume_info;

resume_info parse_resume(char* resume) {
    resume_info info;
    char line[MAX_LINE_LEN];
    int num_lines = 0;

    while (fgets(line, MAX_LINE_LEN, resume)) {
        num_lines++;
        if (strstr(line, "First Name:") || strstr(line, "Last Name:") || strstr(line, "Email:") || strstr(line, "Phone:")) {
            strncpy(info.first_name, line + 12, MAX_LINE_LEN - 12);
            strncpy(info.last_name, line + 18, MAX_LINE_LEN - 18);
            strncpy(info.email, line + 32, MAX_LINE_LEN - 32);
            strncpy(info.phone, line + 46, MAX_LINE_LEN - 46);
        }
    }

    info.first_name[strlen(info.first_name) - 1] = '\0';
    info.last_name[strlen(info.last_name) - 1] = '\0';
    info.email[strlen(info.email) - 1] = '\0';
    info.phone[strlen(info.phone) - 1] = '\0';

    return info;
}

int main() {
    char resume[MAX_RESUME_LEN];
    FILE* fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    fread(resume, MAX_RESUME_LEN, 1, fp);
    fclose(fp);

    resume_info info = parse_resume(resume);
    printf("First Name: %s\n", info.first_name);
    printf("Last Name: %s\n", info.last_name);
    printf("Email: %s\n", info.email);
    printf("Phone: %s\n", info.phone);

    return 0;
}