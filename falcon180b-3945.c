//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to parse the resume and extract relevant information
void parseResume(char* resume, int index, char* name, int* exp, int* edu, char* skills[]) {
    // Base case: end of resume reached
    if (resume[index] == '\0') {
        return;
    }

    // Check for name
    if (strstr(resume + index, "Name:") == resume + index) {
        index += strlen("Name:");
        while (resume[index]!= '\n') {
            strncat(name, resume[index], 1);
            index++;
        }
        name[strcspn(name, "\n")] = '\0'; // Remove newline character
        return;
    }

    // Check for experience
    if (strstr(resume + index, "Experience:") == resume + index) {
        index += strlen("Experience:");
        while (resume[index]!= '\n') {
            strncat(name, resume[index], 1);
            index++;
        }
        name[strcspn(name, "\n")] = '\0'; // Remove newline character
        *exp = atoi(name);
        return;
    }

    // Check for education
    if (strstr(resume + index, "Education:") == resume + index) {
        index += strlen("Education:");
        while (resume[index]!= '\n') {
            strncat(name, resume[index], 1);
            index++;
        }
        name[strcspn(name, "\n")] = '\0'; // Remove newline character
        *edu = atoi(name);
        return;
    }

    // Check for skills
    if (strstr(resume + index, "Skills:") == resume + index) {
        index += strlen("Skills:");
        while (resume[index]!= '\n') {
            strncat(skills[0], resume[index], 1);
            index++;
        }
        skills[0][strcspn(skills[0], "\n")] = '\0'; // Remove newline character
        return;
    }

    // Recursive case: continue parsing
    index++;
    parseResume(resume, index, name, exp, edu, skills);
}

int main() {
    // Sample resume
    char* resume = "Name: John Doe\nExperience: 5 years\nEducation: Bachelor's degree\nSkills: C++, Java, Python\n";

    // Initialize variables
    char name[100] = "";
    int experience = 0;
    int education = 0;
    char skills[100][50] = {""};

    // Parse the resume
    parseResume(resume, 0, name, &experience, &education, skills);

    // Print extracted information
    printf("Name: %s\n", name);
    printf("Experience: %d years\n", experience);
    printf("Education: %d years\n", education);
    printf("Skills:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s\n", skills[i]);
    }

    return 0;
}