//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to parse a resume line by line
void parseResume(FILE *file) {
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        // Remove leading and trailing whitespaces
        line[strcspn(line, "\n")] = '\0';

        // Check if the line is empty or contains only whitespaces
        if (line[0] == '\0' || isspace(line[0])) {
            continue;
        }

        // Check if the line contains a name
        if (strstr(line, "Name:")!= NULL) {
            // Extract the name
            char *name = strstr(line, "Name:") + strlen("Name:");
            name[strcspn(name, "\n")] = '\0';
            printf("Name: %s\n", name);
        }

        // Check if the line contains a contact number
        if (strstr(line, "Phone:")!= NULL) {
            // Extract the phone number
            char *phone = strstr(line, "Phone:") + strlen("Phone:");
            phone[strcspn(phone, "\n")] = '\0';
            printf("Phone: %s\n", phone);
        }

        // Check if the line contains a degree
        if (strstr(line, "Degree:")!= NULL) {
            // Extract the degree
            char *degree = strstr(line, "Degree:") + strlen("Degree:");
            degree[strcspn(degree, "\n")] = '\0';
            printf("Degree: %s\n", degree);
        }

        // Check if the line contains a work experience
        if (strstr(line, "Work Experience:")!= NULL) {
            // Extract the work experience
            char *work_experience = strstr(line, "Work Experience:") + strlen("Work Experience:");
            work_experience[strcspn(work_experience, "\n")] = '\0';
            printf("Work Experience:\n");
            while (work_experience[0]!= '\0') {
                char *company = strstr(work_experience, "Company:") + strlen("Company:");
                company[strcspn(company, "\n")] = '\0';
                printf("- Company: %s\n", company);
                work_experience = strstr(work_experience, "Position:") + strlen("Position:");
                work_experience[strcspn(work_experience, "\n")] = '\0';
                printf("- Position: %s\n", work_experience);
                work_experience = strstr(work_experience, "From:") + strlen("From:");
                work_experience[strcspn(work_experience, "\n")] = '\0';
                printf("- From: %s\n", work_experience);
                work_experience = strstr(work_experience, "To:") + strlen("To:");
                work_experience[strcspn(work_experience, "\n")] = '\0';
                printf("- To: %s\n", work_experience);
                work_experience = strstr(work_experience, "Description:") + strlen("Description:");
                work_experience[strcspn(work_experience, "\n")] = '\0';
                printf("- Description: %s\n", work_experience);
            }
        }
    }
}

int main() {
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    parseResume(file);

    fclose(file);

    return 0;
}