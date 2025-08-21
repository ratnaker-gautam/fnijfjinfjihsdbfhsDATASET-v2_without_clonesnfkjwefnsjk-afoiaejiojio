//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: lively
// A unique C Resume Parsing System example program in a lively style

#include <stdio.h>
#include <string.h>

// Struct to represent a resume
typedef struct {
    char* name;
    char* email;
    char* phone;
    char* skills;
    char* experience;
    char* education;
} Resume;

// Function to parse a resume
void parse_resume(char* file_name) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    Resume resume;
    char line[256];
    while (fgets(line, 256, file)) {
        if (strstr(line, "Name:") != NULL) {
            resume.name = strdup(line);
        } else if (strstr(line, "Email:") != NULL) {
            resume.email = strdup(line);
        } else if (strstr(line, "Phone:") != NULL) {
            resume.phone = strdup(line);
        } else if (strstr(line, "Skills:") != NULL) {
            resume.skills = strdup(line);
        } else if (strstr(line, "Experience:") != NULL) {
            resume.experience = strdup(line);
        } else if (strstr(line, "Education:") != NULL) {
            resume.education = strdup(line);
        }
    }

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);

    fclose(file);
}

int main() {
    parse_resume("resume.txt");
    return 0;
}