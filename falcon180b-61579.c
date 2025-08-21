//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_KEYWORDS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
} Contact;

typedef struct {
    char keyword[MAX_NAME_LENGTH];
    int count;
} Keyword;

int main() {
    FILE *file;
    char line[100];
    char *token;
    int num_keywords = 0;
    Keyword keywords[MAX_KEYWORDS];
    Contact contact;

    // Initialize keywords
    strcpy(keywords[0].keyword, "name");
    strcpy(keywords[1].keyword, "email");
    strcpy(keywords[2].keyword, "phone");
    strcpy(keywords[3].keyword, "address");

    // Read in the resume file
    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Loop through each line in the file
    while (fgets(line, 100, file)!= NULL) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = '\0';

        // Tokenize the line
        token = strtok(line, " ");
        while (token!= NULL) {
            // Check if token matches any of the keywords
            for (int i = 0; i < num_keywords; i++) {
                if (strcmp(token, keywords[i].keyword) == 0) {
                    // If so, store the value in the contact struct
                    switch (i) {
                        case 0:
                            strcpy(contact.name, token);
                            break;
                        case 1:
                            strcpy(contact.email, token);
                            break;
                        case 2:
                            strcpy(contact.phone, token);
                            break;
                        case 3:
                            strcpy(contact.address, token);
                            break;
                    }
                }
            }
            // Otherwise, ignore the token
            token = strtok(NULL, " ");
        }
    }

    // Print out the contact information
    printf("Name: %s\n", contact.name);
    printf("Email: %s\n", contact.email);
    printf("Phone: %s\n", contact.phone);
    printf("Address: %s\n", contact.address);

    return 0;
}