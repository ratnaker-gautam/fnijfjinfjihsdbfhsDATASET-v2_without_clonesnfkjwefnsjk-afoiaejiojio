//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 64
#define MAX_ADDRESS_LENGTH 128
#define MAX_PHONE_LENGTH 16
#define MAX_EMAIL_LENGTH 128
#define MAX_SKILLS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
} Resume;

typedef struct {
    char keyword[MAX_NAME_LENGTH];
    int value;
} KeywordValue;

void parse_resume(Resume* resume) {
    char line[256];
    char* token;
    int i = 0;

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        token = strtok(line, ":");

        if (token == NULL) {
            continue;
        }

        if (i == 0) {
            strcpy(resume->name, token);
        } else if (i == 1) {
            strcpy(resume->address, token);
        } else if (i == 2) {
            strcpy(resume->phone, token);
        } else if (i == 3) {
            strcpy(resume->email, token);
        } else if (i == 4) {
            strcpy(resume->skills, token);
        }

        i++;
    }
}

int main() {
    Resume resume;
    KeywordValue keywords[] = {{"Java", 1}, {"C++", 2}, {"Python", 3}};
    int num_keywords = sizeof(keywords) / sizeof(KeywordValue);
    int score = 0;

    parse_resume(&resume);

    for (int i = 0; i < num_keywords; i++) {
        char* skill = strstr(resume.skills, keywords[i].keyword);

        if (skill!= NULL) {
            score += keywords[i].value;
        }
    }

    printf("Score: %d\n", score);

    return 0;
}