//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char name[MAX_WORD_LENGTH];
    char address[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
} Contact;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    int count = 0;
    Contact contacts[100];

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (count == 0) {
                strcpy(contacts[count].name, token);
            } else if (count == 1) {
                strcpy(contacts[count].address, token);
            } else if (count == 2) {
                strcpy(contacts[count].phone, token);
            } else if (count == 3) {
                strcpy(contacts[count].email, token);
            }
            count++;
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Name\tAddress\tPhone\tEmail\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%s\t%s\n", contacts[i].name, contacts[i].address, contacts[i].phone, contacts[i].email);
    }

    return 0;
}