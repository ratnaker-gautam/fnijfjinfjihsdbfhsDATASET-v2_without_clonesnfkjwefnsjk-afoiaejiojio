//Falcon-180B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 100

struct email {
    char from[MAX_EMAIL_LENGTH];
    char subject[MAX_LINE_LENGTH];
    char body[MAX_LINE_LENGTH];
    time_t timestamp;
};

int num_emails = 0;
struct email emails[MAX_EMAILS];

void read_email(FILE *fp) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        if (line[0] == 'F') {
            if (num_emails >= MAX_EMAILS) {
                printf("Error: Too many emails.\n");
                return;
            }
            strcpy(emails[num_emails].from, line + 2);
        } else if (line[0] == 'S') {
            strcpy(emails[num_emails].subject, line + 2);
        } else if (line[0] == 'B') {
            strcpy(emails[num_emails].body, line + 2);
        }
    }
    emails[num_emails].timestamp = time(NULL);
    num_emails++;
}

void print_email(int index) {
    printf("From: %s\n", emails[index].from);
    printf("Subject: %s\n", emails[index].subject);
    printf("Body:\n%s\n", emails[index].body);
    printf("Timestamp: %s\n\n", ctime(&emails[index].timestamp));
}

void sort_emails() {
    for (int i = 0; i < num_emails - 1; i++) {
        for (int j = i + 1; j < num_emails; j++) {
            if (strcmp(emails[i].from, emails[j].from) > 0) {
                struct email temp = emails[i];
                emails[i] = emails[j];
                emails[j] = temp;
            }
        }
    }
}

int main() {
    FILE *fp = fopen("emails.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open emails.txt.\n");
        return 1;
    }
    read_email(fp);
    fclose(fp);
    sort_emails();
    printf("Number of emails: %d\n", num_emails);
    for (int i = 0; i < num_emails; i++) {
        print_email(i);
    }
    return 0;
}