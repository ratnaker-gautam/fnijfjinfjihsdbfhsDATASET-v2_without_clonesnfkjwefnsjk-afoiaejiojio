//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char summary[200];
} Resume;

int main() {
    char str[1000];
    Resume resume;

    printf("Enter resume text: ");
    fgets(str, 1000, stdin);

    // Parse resume text
    char *ptr = str;
    while (ptr && *ptr) {
        // Extract name
        if (strstr(ptr, "Name:") != NULL) {
            ptr = strstr(ptr, "Name:") + 5;
            strcpy(resume.name, ptr);
        }

        // Extract email
        if (strstr(ptr, "Email:") != NULL) {
            ptr = strstr(ptr, "Email:") + 5;
            strcpy(resume.email, ptr);
        }

        // Extract phone
        if (strstr(ptr, "Phone:") != NULL) {
            ptr = strstr(ptr, "Phone:") + 5;
            strcpy(resume.phone, ptr);
        }

        // Extract address
        if (strstr(ptr, "Address:") != NULL) {
            ptr = strstr(ptr, "Address:") + 5;
            strcpy(resume.address, ptr);
        }

        // Extract summary
        if (strstr(ptr, "Summary:") != NULL) {
            ptr = strstr(ptr, "Summary:") + 5;
            strcpy(resume.summary, ptr);
        }

        ptr++;
    }

    // Print resume information
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);

    return 0;
}