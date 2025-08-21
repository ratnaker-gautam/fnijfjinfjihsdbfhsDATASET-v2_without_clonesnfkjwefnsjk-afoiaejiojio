//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Resume {
    char name[100];
    char address[100];
    char phone[20];
    char email[100];
    char education[100][50];
    char experience[100][50];
};

void parse_resume(struct Resume *resume) {
    // Parse the resume file and populate the struct fields
    // Here, we're assuming a simple file format with each line representing a field
    // and the fields are separated by commas or newlines

    // Open the resume file
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening resume file\n");
        exit(1);
    }

    // Read the resume line by line
    char line[200];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token;
        int i;

        // Find the first comma or newline
        token = strtok(line, ",");
        while (token!= NULL && strstr(token, "\n") == NULL) {
            token = strtok(NULL, ",");
        }

        // Set the name field
        if (strcmp(token, "Name:") == 0) {
            resume->name[0] = '\0';
            token = strtok(NULL, "\n");
            while (token!= NULL && strstr(token, "\n") == NULL) {
                strcat(resume->name, token);
                token = strtok(NULL, "\n");
            }
        }

        // Set the address field
        if (strcmp(token, "Address:") == 0) {
            resume->address[0] = '\0';
            token = strtok(NULL, "\n");
            while (token!= NULL && strstr(token, "\n") == NULL) {
                strcat(resume->address, token);
                token = strtok(NULL, "\n");
            }
        }

        // Set the phone field
        if (strcmp(token, "Phone:") == 0) {
            resume->phone[0] = '\0';
            token = strtok(NULL, "\n");
            while (token!= NULL && strstr(token, "\n") == NULL) {
                strcat(resume->phone, token);
                token = strtok(NULL, "\n");
            }
        }

        // Set the email field
        if (strcmp(token, "Email:") == 0) {
            resume->email[0] = '\0';
            token = strtok(NULL, "\n");
            while (token!= NULL && strstr(token, "\n") == NULL) {
                strcat(resume->email, token);
                token = strtok(NULL, "\n");
            }
        }

        // Set the education field
        if (strcmp(token, "Education:") == 0) {
            int i;
            resume->education[0][0] = '\0';
            token = strtok(NULL, "\n");
            while (token!= NULL && strstr(token, "\n") == NULL) {
                strcat(resume->education, ",");
                strcat(resume->education, token);
                token = strtok(NULL, "\n");
            }
            i = 0;
            while (resume->education[i]!= '\0') {
                strcat(resume->education[i], ",");
                i++;
            }
        }

        // Set the experience field
        if (strcmp(token, "Experience:") == 0) {
            int i;
            resume->experience[0][0] = '\0';
            token = strtok(NULL, "\n");
            while (token!= NULL && strstr(token, "\n") == NULL) {
                strcat(resume->experience, ",");
                strcat(resume->experience, token);
                token = strtok(NULL, "\n");
            }
            i = 0;
            while (resume->experience[i]!= '\0') {
                strcat(resume->experience[i], ",");
                i++;
            }
        }

        // Get the next line
        token = strtok(NULL, ",");
    }

    // Close the resume file
    fclose(fp);
}

int main() {
    struct Resume resume;
    parse_resume(&resume);

    // Print the parsed resume
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    return 0;
}