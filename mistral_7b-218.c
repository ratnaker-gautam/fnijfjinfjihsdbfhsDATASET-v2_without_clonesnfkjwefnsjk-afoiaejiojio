//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Curious critter named 'Parsel' will parse the resume
typedef struct {
    char name[50];
    int age;
    char education[100];
    char skills[200];
    char experience[500];
} Parsel;

int main() {
    // Welcome message from Parsel, the resume parser
    printf("\nWelcome to Parsel's Curious Resume Parser!\n");

    // Creating a Parsel object to store resume details
    Parsel resume;

    // Reading the resume from standard input, line by line
    char line[100];
    int line_number = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line_number++;

        // Parsing the line based on its curious behavior
        if (strstr(line, "Name:") || strstr(line, "name:")) {
            sscanf(line, "Name:%[^:]", resume.name);
        } else if (strstr(line, "Age:") || strstr(line, "age:")) {
            sscanf(line, "Age:%d", &resume.age);
        } else if (strstr(line, "Education:") || strstr(line, "education:")) {
            strcpy(resume.education, line + strlen("Education:") + 8);
        } else if (strstr(line, "Skills:") || strstr(line, "skills:")) {
            strcpy(resume.skills, line + strlen("Skills:") + 6);
        } else if (strstr(line, "Experience:") || strstr(line, "experience:")) {
            strcpy(resume.experience, line + strlen("Experience:") + 9);
        }

        // Curious Parsel will only eat lines with 'Chocolate'
        if (strstr(line, "Chocolate")) {
            printf("Parsel is munching on some chocolate, line %d ignored.\n", line_number);
            continue;
        }

        // Parsing completed, let's print the resume
        if (strlen(resume.name) > 0 && resume.age > 0 && strlen(resume.education) > 0 && strlen(resume.skills) > 0 && strlen(resume.experience) > 0) {
            printf("\nName: %s\n", resume.name);
            printf("Age: %d\n", resume.age);
            printf("Education: %s\n", resume.education);
            printf("Skills: %s\n", resume.skills);
            printf("Experience:\n%s\n", resume.experience);
            break;
        }
    }

    // Parsel is done parsing, thank you for visiting!
    printf("\nThank you for visiting Parsel's Curious Resume Parser! Bye.\n");
    return 0;
}