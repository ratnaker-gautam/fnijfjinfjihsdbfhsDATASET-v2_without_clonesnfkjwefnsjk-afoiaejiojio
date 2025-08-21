//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 8192
#define FROM_LENGTH 256
#define TO_LENGTH 256
#define CC_LENGTH 256
#define BCC_LENGTH 256
#define SUBJECT_LENGTH 256
#define BODY_LENGTH 8192
#define ATTACHMENT_LENGTH 1024

typedef struct {
    char from[FROM_LENGTH];
    char to[TO_LENGTH];
    char cc[CC_LENGTH];
    char bcc[BCC_LENGTH];
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
    char attachment[ATTACHMENT_LENGTH];
} email;

int main() {
    email msg;
    char line[MAX_LINE_LENGTH];
    char subject[SUBJECT_LENGTH];
    char body[BODY_LENGTH];
    char attachment[ATTACHMENT_LENGTH];
    int state = 0;
    int body_start = 0;
    int attachment_start = 0;
    int attachment_end = 0;
    int i;

    printf("Enter the email:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);

    printf("From: %s\n", msg.from);
    printf("To: %s\n", msg.to);
    printf("CC: %s\n", msg.cc);
    printf("BCC: %s\n", msg.bcc);
    printf("Subject: %s\n", msg.subject);
    printf("Body:\n%s\n", msg.body);
    printf("Attachment:\n%s\n", msg.attachment);

    return 0;
}