//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Resume {
    char name[20];
    char email[50];
    char phone[20];
    char address[100];
    char summary[200];
    struct Resume* next;
} Resume;

Resume* parse_resume(char* resume_text) {
    Resume* head = NULL;
    char* line = strtok(resume_text, "\n");
    while (line) {
        char* key = strtok(line, ":");
        char* value = strtok(NULL, ":");
        if (strcmp(key, "Name:") == 0) {
            strcpy(head->name, value);
        } else if (strcmp(key, "Email:") == 0) {
            strcpy(head->email, value);
        } else if (strcmp(key, "Phone:") == 0) {
            strcpy(head->phone, value);
        } else if (strcmp(key, "Address:") == 0) {
            strcpy(head->address, value);
        } else if (strcmp(key, "Summary:") == 0) {
            strcpy(head->summary, value);
        } else {
            head = malloc(sizeof(Resume));
            head->next = NULL;
            strcpy(head->name, "");
            strcpy(head->email, "");
            strcpy(head->phone, "");
            strcpy(head->address, "");
            strcpy(head->summary, "");
            head = head->next;
        }
        line = strtok(NULL, "\n");
    }
    return head;
}

int main() {
    char* resume_text = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 123-456-7890\nAddress: 123 Main St., New York, NY 10001\nSummary: Experienced software engineer with 5+ years of experience in the technology industry.\n";
    Resume* head = parse_resume(resume_text);
    printf("Name: %s\n", head->name);
    printf("Email: %s\n", head->email);
    printf("Phone: %s\n", head->phone);
    printf("Address: %s\n", head->address);
    printf("Summary: %s\n", head->summary);
    return 0;
}