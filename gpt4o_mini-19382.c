//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define NAME_SIZE 100
#define EMAIL_SIZE 100
#define PHONE_SIZE 15
#define SKILL_SIZE 50
#define LANG_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    char email[EMAIL_SIZE];
    char phone[PHONE_SIZE];
    char skills[5][SKILL_SIZE];
    int skill_count;
    char languages[5][LANG_SIZE];
    int lang_count;
} Resume;

void parse_line(const char *line, Resume *resume) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:")) {
        char skill[SKILL_SIZE];
        char *token = strtok(line + strlen("Skills: "), ",");
        resume->skill_count = 0;

        while (token != NULL && resume->skill_count < 5) {
            sscanf(token, " %s", skill);
            strcpy(resume->skills[resume->skill_count++], skill);
            token = strtok(NULL, ",");
        }
    } else if (strstr(line, "Languages:")) {
        char lang[LANG_SIZE];
        char *token = strtok(line + strlen("Languages: "), ",");
        resume->lang_count = 0;

        while (token != NULL && resume->lang_count < 5) {
            sscanf(token, " %s", lang);
            strcpy(resume->languages[resume->lang_count++], lang);
            token = strtok(NULL, ",");
        }
    }
}

void display_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    
    printf("\nLanguages: ");
    for (int j = 0; j < resume->lang_count; j++) {
        printf("%s", resume->languages[j]);
        if (j < resume->lang_count - 1) {
            printf(", ");
        }
    }
    
    printf("\n");
}

int main(void) {
    FILE *file;
    char line[MAX_SIZE];
    Resume my_resume;
    my_resume.skill_count = 0;
    my_resume.lang_count = 0;

    // Open a hypothetical resume.txt file
    file = fopen("resume.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &my_resume);
    }

    fclose(file);

    display_resume(&my_resume);
    
    return 0;
}