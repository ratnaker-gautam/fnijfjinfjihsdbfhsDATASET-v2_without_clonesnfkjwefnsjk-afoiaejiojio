//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract relevant information from the resume
void extractResume(char* resume) {
    char* section = NULL;
    char* info = NULL;

    // Find the start of each section
    section = strstr(resume, "Education");
    while (section!= NULL) {
        printf("Education: ");
        info = strstr(section, "degree");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "degree");
        }
        info = strstr(section, "school");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "school");
        }
        info = strstr(section, "gpa");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "gpa");
        }
        info = strstr(section, "date");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "date");
        }
        section = strstr(section, "Experience");
    }

    // Find the start of each section
    section = strstr(resume, "Experience");
    while (section!= NULL) {
        printf("Experience: ");
        info = strstr(section, "company");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "company");
        }
        info = strstr(section, "position");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "position");
        }
        info = strstr(section, "date");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "date");
        }
        section = strstr(section, "Skills");
    }

    // Find the start of each section
    section = strstr(resume, "Skills");
    while (section!= NULL) {
        printf("Skills: ");
        info = strstr(section, "skill");
        while (info!= NULL) {
            printf("%s\n", info);
            info = strstr(info, "skill");
        }
        section = strstr(section, "language");
        while (section!= NULL) {
            printf("%s\n", section);
            section = strstr(section, "language");
        }
    }

    free(section);
    free(info);
}

// Main function
int main() {
    char* resume = "Education: Bachelor of Science, Computer Science, University of California, Los Angeles, June 2016\nExperience:\nCompany: Google, Software Engineer, Mountain View, CA, January 2017 - Present\nPosition: Software Engineer\nDate: January 2017 - Present\nSkills:\nSkill: Python\nLanguage: English\n";
    extractResume(resume);
    return 0;
}