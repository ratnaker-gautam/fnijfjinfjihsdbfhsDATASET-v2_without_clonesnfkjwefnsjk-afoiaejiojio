//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64

typedef struct {
    char name[MAX_WORD_LEN];
    char email[MAX_WORD_LEN];
    char phone[MAX_WORD_LEN];
    char address[MAX_LINE_LEN];
} Contact;

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char delim[] = " \t\r\n";
    Contact contact;
    int count = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *token = strtok(line, delim);
        while (token!= NULL) {
            if (count == 0) {
                strcpy(contact.name, token);
            } else if (count == 1) {
                strcpy(contact.email, token);
            } else if (count == 2) {
                strcpy(contact.phone, token);
            } else {
                strcat(contact.address, token);
                strcat(contact.address, " ");
            }
            count++;
            token = strtok(NULL, delim);
        }
        count = 0;
    }

    fclose(fp);
    printf("Name: %s\n", contact.name);
    printf("Email: %s\n", contact.email);
    printf("Phone: %s\n", contact.phone);
    printf("Address: %s\n", contact.address);

    return 0;
}