//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_MESSAGE_LENGTH 1000
#define MAX_RECIPIENTS 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} recipient;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
    int num_recipients;
    recipient recipients[MAX_RECIPIENTS];
} email;

void add_recipient(recipient* r, char* name, char* email) {
    strncpy(r->name, name, MAX_NAME_LENGTH);
    strncpy(r->email, email, MAX_EMAIL_LENGTH);
}

int main() {
    FILE* fp;
    char filename[MAX_SUBJECT_LENGTH];
    char line[MAX_SUBJECT_LENGTH];
    email e;
    recipient r;
    int i, j, num_emails = 0;

    printf("Enter the name of the mailing list file: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_SUBJECT_LENGTH, fp)!= NULL) {
        if (line[0] == '#') {
            continue;
        }

        e.num_recipients = 0;
        sscanf(line, "%s %s %s", e.subject, e.message, e.recipients[0].email);
        e.recipients[0].name[0] = '\0';

        while (fgets(line, MAX_SUBJECT_LENGTH, fp)!= NULL) {
            if (line[0] == '#') {
                break;
            }

            add_recipient(&e.recipients[e.num_recipients], line, "");
            e.num_recipients++;
        }

        num_emails++;
    }

    fclose(fp);

    printf("Total number of emails: %d\n", num_emails);

    for (i = 0; i < num_emails; i++) {
        printf("Email %d:\n", i+1);
        printf("Subject: %s\n", e.subject);
        printf("Message:\n%s\n", e.message);
        printf("Recipients:\n");

        for (j = 0; j < e.num_recipients; j++) {
            printf("%s (%s)\n", e.recipients[j].name, e.recipients[j].email);
        }

        printf("\n");
    }

    return 0;
}