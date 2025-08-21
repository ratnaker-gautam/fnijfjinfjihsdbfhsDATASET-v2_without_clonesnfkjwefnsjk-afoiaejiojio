//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to parse resume
int parse_resume(char* filename) {
    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Read the file line by line
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Check for end of file
        if (strstr(line, "end of file")!= NULL) {
            break;
        }

        // Check for header
        if (strstr(line, "-----")!= NULL) {
            continue;
        }

        // Check for name
        if (strstr(line, "name: ")!= NULL) {
            // Extract name
            char* name = strstr(line, "name: ");
            name += 5; // Skip "name: "
            char* end = strstr(name, "\n");
            char* temp = strdup(name);
            temp[end - name] = '\0'; // Add \n character
            printf("Name: %s\n", temp);
            free(temp);
            continue;
        }

        // Check for email
        if (strstr(line, "email: ")!= NULL) {
            // Extract email
            char* email = strstr(line, "email: ");
            email += 7; // Skip "email: "
            char* end = strstr(email, "\n");
            char* temp = strdup(email);
            temp[end - email] = '\0'; // Add \n character
            printf("Email: %s\n", temp);
            free(temp);
            continue;
        }

        // Check for phone number
        if (strstr(line, "phone_number: ")!= NULL) {
            // Extract phone number
            char* phone = strstr(line, "phone_number: ");
            phone += 13; // Skip "phone_number: "
            char* end = strstr(phone, "\n");
            char* temp = strdup(phone);
            temp[end - phone] = '\0'; // Add \n character
            printf("Phone Number: %s\n", temp);
            free(temp);
            continue;
        }

        // Check for skills
        if (strstr(line, "skills: ")!= NULL) {
            // Extract skills
            char* skills = strstr(line, "skills: ");
            skills += 8; // Skip "skills: "
            char* end = strstr(skills, "\n");
            char* temp = strdup(skills);
            temp[end - skills] = '\0'; // Add \n character
            printf("Skills: %s\n", temp);
            free(temp);
            continue;
        }
    }

    // Close the file
    fclose(file);

    return 0;
}

int main() {
    // Get filename from user
    char filename[256];
    printf("Enter filename: ");
    fgets(filename, sizeof(filename), stdin);

    // Call parse_resume function
    int result = parse_resume(filename);

    // Check for errors
    if (result!= 0) {
        printf("Error parsing resume\n");
    } else {
        printf("Resume parsed successfully\n");
    }

    return 0;
}