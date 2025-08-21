//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 500

typedef struct {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
    char address[MAX_LINE_LENGTH];
} Contact;

typedef struct {
    int num_contacts;
    Contact contacts[100];
} Resume;

Resume parse_resume(FILE *fp) {
    Resume resume = {0};
    char line[MAX_LINE_LENGTH];
    char *token;
    Contact contact = {0};
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strlen(line) == 0) {
            continue;
        }
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(contact.name, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(contact.email, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(contact.phone, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(contact.address, token);
        resume.contacts[i] = contact;
        i++;
    }
    resume.num_contacts = i;
    return resume;
}

void print_resume(Resume resume) {
    int i;
    for (i = 0; i < resume.num_contacts; i++) {
        printf("Name: %s\n", resume.contacts[i].name);
        printf("Email: %s\n", resume.contacts[i].email);
        printf("Phone: %s\n", resume.contacts[i].phone);
        printf("Address: %s\n", resume.contacts[i].address);
        printf("\n");
    }
}

int main() {
    FILE *fp;
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("File not found.\n");
        exit(1);
    }
    Resume resume = parse_resume(fp);
    fclose(fp);
    print_resume(resume);
    return 0;
}