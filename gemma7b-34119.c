//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255

typedef struct ResumeEntry {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    struct ResumeEntry* next;
} ResumeEntry;

ResumeEntry* parse_resume(char* resume_text) {
    ResumeEntry* head = NULL;
    char* name_start = NULL;
    char* email_start = NULL;
    char* phone_start = NULL;
    char* address_start = NULL;

    // Parse the resume text to find the name, email, phone, and address sections
    name_start = strstr(resume_text, "Name:");
    email_start = strstr(resume_text, "Email:");
    phone_start = strstr(resume_text, "Phone:");
    address_start = strstr(resume_text, "Address:");

    // Create a new resume entry for each section
    while (name_start && email_start && phone_start && address_start) {
        ResumeEntry* new_entry = malloc(sizeof(ResumeEntry));

        // Extract the name, email, phone, and address from the text
        strncpy(new_entry->name, name_start + 5, MAX_NAME_LENGTH - 1);
        strncpy(new_entry->email, email_start + 6, MAX_NAME_LENGTH - 1);
        strncpy(new_entry->phone, phone_start + 7, MAX_NAME_LENGTH - 1);
        strncpy(new_entry->address, address_start + 8, MAX_NAME_LENGTH - 1);

        // Add the new entry to the linked list
        new_entry->next = head;
        head = new_entry;
    }

    return head;
}

int main() {
    char* resume_text = "Name: John Doe\nEmail: john.doe@example.com\nPhone: (123) 456-7890\nAddress: 123 Main St., New York, NY 10001\n\nName: Jane Doe\nEmail: jane.doe@example.com\nPhone: (456) 789-0123\nAddress: 456 Oak Ave., Los Angeles, CA 90023";

    ResumeEntry* head = parse_resume(resume_text);

    // Print the resume entries
    for (ResumeEntry* entry = head; entry; entry = entry->next) {
        printf("Name: %s\n", entry->name);
        printf("Email: %s\n", entry->email);
        printf("Phone: %s\n", entry->phone);
        printf("Address: %s\n\n", entry->address);
    }

    return 0;
}