//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char name[MAX_WORD_LEN];
    char company[MAX_WORD_LEN];
    char position[MAX_WORD_LEN];
    char email[MAX_WORD_LEN];
    char phone[MAX_WORD_LEN];
} Contact;

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *token;
    int count = 0;
    Contact contacts[MAX_WORDS];

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        count++;
        if (count > MAX_WORDS) {
            printf("Error: too many words in the resume\n");
            exit(1);
        }
        token = strtok(line, " ");
        while (token!= NULL) {
            if (count == 1) {
                strcpy(contacts[count-1].name, token);
            } else if (count == 2) {
                strcpy(contacts[count-1].company, token);
            } else if (count == 3) {
                strcpy(contacts[count-1].position, token);
            } else if (count == 4) {
                strcpy(contacts[count-1].email, token);
            } else if (count == 5) {
                strcpy(contacts[count-1].phone, token);
            }
            token = strtok(NULL, " ");
            count++;
        }
    }

    fclose(fp);

    printf("Name: %s\n", contacts[0].name);
    printf("Company: %s\n", contacts[0].company);
    printf("Position: %s\n", contacts[0].position);
    printf("Email: %s\n", contacts[0].email);
    printf("Phone: %s\n", contacts[0].phone);

    return 0;
}