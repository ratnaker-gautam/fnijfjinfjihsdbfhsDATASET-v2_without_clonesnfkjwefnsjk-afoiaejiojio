//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char address[MAX_LINE_LENGTH];
    char skills[MAX_LINE_LENGTH];
} ParsedData;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    ParsedData parsed_data;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_lines++;

        // Check for name
        if (strstr(line, "Name:")!= NULL) {
            strcpy(parsed_data.name, line + 6);
        }
        // Check for email
        else if (strstr(line, "Email:")!= NULL) {
            strcpy(parsed_data.email, line + 7);
        }
        // Check for phone number
        else if (strstr(line, "Phone:")!= NULL) {
            strcpy(parsed_data.phone, line + 7);
        }
        // Check for address
        else if (strstr(line, "Address:")!= NULL) {
            strcpy(parsed_data.address, line + 9);
        }
        // Check for skills
        else if (strstr(line, "Skills:")!= NULL) {
            strcpy(parsed_data.skills, line + 7);
        }
    }

    printf("Name: %s\n", parsed_data.name);
    printf("Email: %s\n", parsed_data.email);
    printf("Phone: %s\n", parsed_data.phone);
    printf("Address: %s\n", parsed_data.address);
    printf("Skills: %s\n", parsed_data.skills);

    fclose(fp);
    return 0;
}