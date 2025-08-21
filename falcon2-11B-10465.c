//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

// Function to parse a resume
void parseResume(char* resume, char* name, char* email, char* phone, char* address) {
    char* tokens[10];
    int numTokens = 0;

    // Tokenize the resume into tokens
    char* token = strtok(resume, " \t");
    while (token!= NULL) {
        tokens[numTokens++] = token;
        token = strtok(NULL, " \t");
    }

    // Find the name, email, phone, and address tokens
    char* nameToken = strstr(tokens[0], "name");
    char* emailToken = strstr(tokens[0], "email");
    char* phoneToken = strstr(tokens[0], "phone");
    char* addressToken = strstr(tokens[0], "address");

    // Copy the tokens to the provided buffers
    strncpy(name, nameToken, strlen(nameToken) - 5);
    name[strlen(nameToken) - 5] = '\0';

    strncpy(email, emailToken, strlen(emailToken) - 6);
    email[strlen(emailToken) - 6] = '\0';

    strncpy(phone, phoneToken, strlen(phoneToken) - 7);
    phone[strlen(phoneToken) - 7] = '\0';

    strncpy(address, addressToken, strlen(addressToken) - 7);
    address[strlen(addressToken) - 7] = '\0';
}

int main() {
    char resume[] = "John Doe\tjohn@example.com\t123-456-7890\t123 Main St\nJane Smith\tjane@example.com\t098-765-4321\t456 Oak Ave\n";
    char name[100];
    char email[100];
    char phone[100];
    char address[100];

    // Parse the resume
    parseResume(resume, name, email, phone, address);

    // Print the parsed information
    printf("Name: %s\nEmail: %s\nPhone: %s\nAddress: %s\n", name, email, phone, address);

    return 0;
}