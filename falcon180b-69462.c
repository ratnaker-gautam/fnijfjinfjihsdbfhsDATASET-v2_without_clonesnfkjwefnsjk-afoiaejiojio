//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_RECIPIENTS 10

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} recipient;

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_recipients;
    recipient recipients[MAX_RECIPIENTS];
} email;

void read_recipients(email* e) {
    char line[MAX_SUBJECT_LENGTH];
    printf("Enter recipients (name email): ");
    fgets(line, MAX_SUBJECT_LENGTH, stdin);
    char* token = strtok(line, " ");
    int i = 0;
    while (token!= NULL) {
        if (i >= MAX_RECIPIENTS) {
            printf("Too many recipients.\n");
            break;
        }
        strcpy(e->recipients[i].name, token);
        printf("Enter %s's email: ", e->recipients[i].name);
        fgets(line, MAX_SUBJECT_LENGTH, stdin);
        strcpy(e->recipients[i].email, line);
        token = strtok(NULL, " ");
        i++;
    }
    e->num_recipients = i;
}

void send_email(email* e) {
    FILE* fp;
    fp = fopen("email.txt", "w");
    if (fp == NULL) {
        printf("Cannot create email.txt.\n");
        exit(1);
    }
    fprintf(fp, "Subject: %s\n", e->subject);
    fprintf(fp, "To: ");
    for (int i = 0; i < e->num_recipients; i++) {
        fprintf(fp, "%s <%s> ", e->recipients[i].name, e->recipients[i].email);
    }
    fprintf(fp, "\n");
    fprintf(fp, "%s\n", e->body);
    fclose(fp);
    printf("Email sent successfully.\n");
}

int main() {
    email e;
    printf("Enter subject: ");
    fgets(e.subject, MAX_SUBJECT_LENGTH, stdin);
    printf("Enter body: ");
    fgets(e.body, MAX_BODY_LENGTH, stdin);
    read_recipients(&e);
    send_email(&e);
    return 0;
}