//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char name[MAX_WORD_LEN];
    char address[MAX_WORD_LEN];
    char phone[MAX_WORD_LEN];
} Contact;

typedef struct {
    int count;
    Contact contacts[100];
} Resume;

Resume parseResume(FILE *fp) {
    Resume resume = {0};
    char line[MAX_LINE_LEN];
    char *word;
    Contact *contact;

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        contact = &resume.contacts[resume.count];
        word = strtok(line, " ");
        while (word!= NULL) {
            if (strcmp(word, "Name:") == 0) {
                strcpy(contact->name, strtok(NULL, " "));
            } else if (strcmp(word, "Address:") == 0) {
                strcpy(contact->address, strtok(NULL, " "));
            } else if (strcmp(word, "Phone:") == 0) {
                strcpy(contact->phone, strtok(NULL, " "));
            }
            word = strtok(NULL, " ");
        }
        resume.count++;
    }

    return resume;
}

void printResume(Resume resume) {
    int i;

    for (i = 0; i < resume.count; i++) {
        printf("Name: %s\n", resume.contacts[i].name);
        printf("Address: %s\n", resume.contacts[i].address);
        printf("Phone: %s\n\n", resume.contacts[i].phone);
    }
}

int main() {
    FILE *fp;
    Resume resume;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    resume = parseResume(fp);
    printResume(resume);

    fclose(fp);
    return 0;
}