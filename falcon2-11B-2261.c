//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

// Function to parse a resume
int parse_resume(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Failed to open file '%s'\n", filename);
        return -1;
    }

    char line[100];
    char* token;
    char* name;
    char* company;
    char* title;
    char* location;
    char* email;
    char* phone;
    char* skills[10];

    // Read each line from the file
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "Name:")!= NULL) {
            token = strtok(line, ":");
            name = token;
        }
        else if (strstr(line, "Company:")!= NULL) {
            token = strtok(line, ":");
            company = token;
        }
        else if (strstr(line, "Title:")!= NULL) {
            token = strtok(line, ":");
            title = token;
        }
        else if (strstr(line, "Location:")!= NULL) {
            token = strtok(line, ":");
            location = token;
        }
        else if (strstr(line, "Email:")!= NULL) {
            token = strtok(line, ":");
            email = token;
        }
        else if (strstr(line, "Phone:")!= NULL) {
            token = strtok(line, ":");
            phone = token;
        }
        else if (strstr(line, "Skills:")!= NULL) {
            token = strtok(line, ":");
            for (int i = 0; i < 10; i++) {
                skills[i] = token;
                token = strtok(NULL, ",");
            }
        }
    }

    // Close the file
    fclose(fp);

    // Print the parsed information
    printf("Name: %s\n", name);
    printf("Company: %s\n", company);
    printf("Title: %s\n", title);
    printf("Location: %s\n", location);
    printf("Email: %s\n", email);
    printf("Phone: %s\n", phone);
    printf("Skills: ");
    for (int i = 0; i < 10; i++) {
        printf("%s ", skills[i]);
    }
    printf("\n");

    return 0;
}

int main() {
    char filename[100];
    printf("Enter the filename of the resume: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0';
    if (parse_resume(filename)!= 0) {
        printf("Failed to parse the resume\n");
    }
    else {
        printf("Resume parsed successfully\n");
    }
    return 0;
}