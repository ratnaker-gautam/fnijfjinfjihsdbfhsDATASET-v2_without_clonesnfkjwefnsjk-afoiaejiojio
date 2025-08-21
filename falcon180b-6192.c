//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 256

typedef struct {
    char name[MAX_LINE_SIZE];
    char address[MAX_LINE_SIZE];
    char phone[MAX_LINE_SIZE];
} Contact;

typedef struct {
    int num_contacts;
    Contact contacts[10];
} Resume;

void add_contact(Resume *resume, char *name, char *address, char *phone) {
    int i;
    for (i = 0; i < resume->num_contacts; i++) {
        if (strcmp(resume->contacts[i].name, name) == 0) {
            strcpy(resume->contacts[i].address, address);
            strcpy(resume->contacts[i].phone, phone);
            return;
        }
    }
    if (resume->num_contacts >= 10) {
        printf("Error: Maximum number of contacts reached.\n");
        return;
    }
    strcpy(resume->contacts[resume->num_contacts].name, name);
    strcpy(resume->contacts[resume->num_contacts].address, address);
    strcpy(resume->contacts[resume->num_contacts].phone, phone);
    resume->num_contacts++;
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char name[MAX_LINE_SIZE];
    char address[MAX_LINE_SIZE];
    char phone[MAX_LINE_SIZE];
    Resume resume = {0};
    int i;

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            sscanf(line, "Name:%s", name);
            add_contact(&resume, name, "", "");
        } else if (strstr(line, "Address:")!= NULL) {
            sscanf(line, "Address:%s", address);
            add_contact(&resume, "", address, "");
        } else if (strstr(line, "Phone:")!= NULL) {
            sscanf(line, "Phone:%s", phone);
            add_contact(&resume, "", "", phone);
        }
    }

    fclose(file);

    for (i = 0; i < resume.num_contacts; i++) {
        printf("Name: %s\n", resume.contacts[i].name);
        printf("Address: %s\n", resume.contacts[i].address);
        printf("Phone: %s\n\n", resume.contacts[i].phone);
    }

    return 0;
}