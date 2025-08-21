//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SKILLS 100

typedef struct {
    char name[100];
    char email[100];
    char phone[15];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

void init_resume(Resume *resume) {
    strcpy(resume->name, "Unknown");
    strcpy(resume->email, "Not specified");
    strcpy(resume->phone, "Not provided");
    resume->skill_count = 0;
}

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            char *token = strtok(line + 7, ","); // Skip "Skills: "
            while (token && resume->skill_count < MAX_SKILLS) {
                sscanf(token, " %[^\n]", resume->skills[resume->skill_count++]);
                token = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("\n🎉 Happy to Present the Parsed Resume! 🎉\n");
    printf("-----------------------------------------\n");
    printf("Name       : %s\n", resume->name);
    printf("Email      : %s\n", resume->email);
    printf("Phone      : %s\n", resume->phone);
    printf("Skills     : ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s%s", resume->skills[i], (i == resume->skill_count - 1) ? "\n" : ", ");
    }
    printf("-----------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("🎈 Please provide the resume file name as an argument! 🎈\n");
        return 1;
    }

    Resume my_resume;
    init_resume(&my_resume);
    parse_resume(argv[1], &my_resume);
    display_resume(&my_resume);

    return 0;
}