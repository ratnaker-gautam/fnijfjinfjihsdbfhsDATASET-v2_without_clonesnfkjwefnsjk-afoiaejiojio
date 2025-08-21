//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

typedef struct ResumeEntry {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} ResumeEntry;

int main() {
    char input[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];

    // Create a resume entry
    ResumeEntry resumeEntry;

    // Get the user's input
    printf("Enter your name: ");
    fgets(input, MAX_NAME_LENGTH, stdin);

    // Remove the newline character from the user's input
    input[strcspn(input, "\n")] = '\0';

    // Copy the user's input into the resume entry
    strcpy(resumeEntry.name, input);

    printf("Enter your email address: ");
    fgets(email, MAX_NAME_LENGTH, stdin);

    // Remove the newline character from the user's input
    email[strcspn(email, "\n")] = '\0';

    // Copy the user's email address into the resume entry
    strcpy(resumeEntry.email, email);

    printf("Enter your phone number: ");
    fgets(phone, MAX_NAME_LENGTH, stdin);

    // Remove the newline character from the user's input
    phone[strcspn(phone, "\n")] = '\0';

    // Copy the user's phone number into the resume entry
    strcpy(resumeEntry.phone, phone);

    printf("Enter your address: ");
    fgets(address, MAX_NAME_LENGTH, stdin);

    // Remove the newline character from the user's input
    address[strcspn(address, "\n")] = '\0';

    // Copy the user's address into the resume entry
    strcpy(resumeEntry.address, address);

    printf("Enter your experience: ");
    fgets(experience, MAX_EXPERIENCE_LENGTH, stdin);

    // Remove the newline character from the user's input
    experience[strcspn(experience, "\n")] = '\0';

    // Copy the user's experience into the resume entry
    strcpy(resumeEntry.experience, experience);

    // Print the resume entry
    printf("Name: %s\n", resumeEntry.name);
    printf("Email: %s\n", resumeEntry.email);
    printf("Phone: %s\n", resumeEntry.phone);
    printf("Address: %s\n", resumeEntry.address);
    printf("Experience: %s\n", resumeEntry.experience);

    return 0;
}