//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to parse a resume line by line
void parseResume(FILE* fp) {
    char line[100];
    char* token;
    bool isName = false;
    bool isEmail = false;
    bool isPhone = false;
    bool isAddress = false;
    bool isSkill = false;

    // Read each line from the file
    while (fgets(line, sizeof(line), fp)) {
        // Remove trailing whitespace and null character
        line[strcspn(line, "\r\n")] = '\0';

        // Tokenize the line into individual words
        token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "Name:") == 0) {
                isName = true;
            } else if (strcmp(token, "Email:") == 0) {
                isEmail = true;
            } else if (strcmp(token, "Phone:") == 0) {
                isPhone = true;
            } else if (strcmp(token, "Address:") == 0) {
                isAddress = true;
            } else if (strcmp(token, "Skill:") == 0) {
                isSkill = true;
            }

            token = strtok(NULL, " ");
        }
    }
}

int main() {
    FILE* fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Failed to open file\n");
        return 1;
    }

    parseResume(fp);

    fclose(fp);

    return 0;
}