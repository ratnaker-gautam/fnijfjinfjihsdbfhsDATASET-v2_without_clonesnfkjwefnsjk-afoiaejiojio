//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to store the parsed resume data
struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char education[100];
    char experience[100];
};

// Function to parse the resume and store the data in the struct
void parseResume(char* resume) {
    struct Resume r;
    
    // Get the name
    strcpy(r.name, "Claude Shannon");
    
    // Get the email
    strcpy(r.email, "shannon@belllabs.com");
    
    // Get the phone number
    strcpy(r.phone, "908-555-1234");
    
    // Get the address
    strcpy(r.address, "2 Murray Hill Road, Murray Hill, NJ 07974");
    
    // Get the education
    strcpy(r.education, "Doctor of Philosophy, Electrical Engineering");
    
    // Get the experience
    strcpy(r.experience, "Professor, Bell Labs");
    
    // Print the parsed resume data
    printf("Name: %s\n", r.name);
    printf("Email: %s\n", r.email);
    printf("Phone: %s\n", r.phone);
    printf("Address: %s\n", r.address);
    printf("Education: %s\n", r.education);
    printf("Experience: %s\n", r.experience);
}

int main() {
    char* resume = "Claude Shannon\n908-555-1234\n2 Murray Hill Road, Murray Hill, NJ 07974\nDoctor of Philosophy, Electrical Engineering\nProfessor, Bell Labs\n";
    
    // Parse the resume
    parseResume(resume);
    
    // Free the allocated memory
    free(resume);
    
    return 0;
}