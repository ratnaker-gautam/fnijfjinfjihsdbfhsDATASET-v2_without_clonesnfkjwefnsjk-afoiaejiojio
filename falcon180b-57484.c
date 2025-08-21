//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_LINE_LEN 200

// Struct to store candidate information
typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_LINE_LEN];
    char phone[MAX_LINE_LEN];
    char address[MAX_LINE_LEN];
} Candidate;

void parseResume(FILE *resume, Candidate *candidate) {
    char line[MAX_LINE_LEN];
    int section = 0; // 0 for name, 1 for email, 2 for phone, 3 for address
    while (fgets(line, MAX_LINE_LEN, resume)!= NULL) {
        if (section == 0) { // Name section
            strcpy(candidate->name, line);
        } else if (section == 1) { // Email section
            strcpy(candidate->email, line);
        } else if (section == 2) { // Phone section
            strcpy(candidate->phone, line);
        } else if (section == 3) { // Address section
            strcpy(candidate->address, line);
        }
        if (line[0] == '\n') { // End of section
            section++;
        }
    }
}

int main() {
    FILE *resume;
    Candidate candidate;

    resume = fopen("resume.txt", "r");
    if (resume == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }

    parseResume(resume, &candidate);

    printf("Name: %s\n", candidate.name);
    printf("Email: %s\n", candidate.email);
    printf("Phone: %s\n", candidate.phone);
    printf("Address: %s\n", candidate.address);

    fclose(resume);
    return 0;
}