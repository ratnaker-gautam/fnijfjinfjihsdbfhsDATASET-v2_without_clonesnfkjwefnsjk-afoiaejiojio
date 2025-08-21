//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to parse a resume line
int parseResumeLine(char *line) {
    // Split the line into individual fields
    char *fields[10];
    char *field = strtok(line, ",");
    int i = 0;
    while (field!= NULL) {
        fields[i++] = field;
        field = strtok(NULL, ",");
    }

    // Check if all fields are present
    if (i!= 10) {
        return -1;
    }

    // Check if all fields are alphanumeric
    int j = 0;
    while (j < i) {
        if (isalpha(fields[j][0]) == 0 || isdigit(fields[j][0])) {
            return -1;
        }
        j++;
    }

    // Check if all fields are of the same length
    int len = strlen(fields[0]);
    for (j = 1; j < i; j++) {
        if (strlen(fields[j])!= len) {
            return -1;
        }
    }

    // Check if all fields are present in the resume
    int k = 0;
    for (j = 0; j < i; j++) {
        char *field1 = fields[j];
        char *field2 = fields[j + 1];
        if (strcmp(field1, field2)!= 0) {
            return -1;
        }
        k++;
    }

    // If all checks pass, return 1
    return 1;
}

// Function to parse a resume
int parseResume(char *resume) {
    char line[100];
    char *field;
    int i = 0;
    while (fgets(line, sizeof(line), resume)) {
        field = strtok(line, "\n");
        if (field == NULL) {
            continue;
        }
        if (parseResumeLine(field) == 1) {
            printf("%s\n", field);
        }
    }
    return 0;
}

int main() {
    char resume[] = "John Smith,1000 Main St,123-456-7890,john@example.com,Software Engineer,10/1/2020,5 years,Java,C++,Python,Linux";
    parseResume(resume);
    return 0;
}