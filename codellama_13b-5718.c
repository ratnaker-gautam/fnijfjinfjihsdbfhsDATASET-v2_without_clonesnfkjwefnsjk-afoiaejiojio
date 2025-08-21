//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: shocked
// Unique C Resume Parsing System example program
#include <stdio.h>
#include <string.h>

// Structure to store information about a resume
struct Resume {
    char name[100];
    char email[100];
    char phone[10];
    char address[100];
    char education[100];
    char experience[100];
    char skills[100];
};

// Function to parse a resume file and store its information in a Resume structure
void parse_resume(char *filename, struct Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char line[100];
    while (fgets(line, 100, file) != NULL) {
        if (strstr(line, "Name:") != NULL) {
            strcpy(resume->name, line + 5);
        } else if (strstr(line, "Email:") != NULL) {
            strcpy(resume->email, line + 6);
        } else if (strstr(line, "Phone:") != NULL) {
            strcpy(resume->phone, line + 6);
        } else if (strstr(line, "Address:") != NULL) {
            strcpy(resume->address, line + 8);
        } else if (strstr(line, "Education:") != NULL) {
            strcpy(resume->education, line + 9);
        } else if (strstr(line, "Experience:") != NULL) {
            strcpy(resume->experience, line + 10);
        } else if (strstr(line, "Skills:") != NULL) {
            strcpy(resume->skills, line + 7);
        }
    }

    fclose(file);
}

// Function to print the information stored in a Resume structure
void print_resume(struct Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    struct Resume resume;
    parse_resume("resume.txt", &resume);
    print_resume(resume);
    return 0;
}