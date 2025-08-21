//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 512
#define MAX_EMAIL_ADDRESS_LENGTH 256
#define MAX_EMAIL_BODY_LENGTH 4096

// Function to trim leading and trailing whitespace from a string
char *trim(char *str) {
    char *end;
    
    // Trim leading whitespace
    while(isspace(*str)) str++;
    
    // Trim trailing whitespace
    end = str + strlen(str) - 1;
    while(end > str && isspace(*end)) end--;
    
    // Null-terminate the string
    *++end = '\0';
    
    return str;
}

// Function to send an email
int send_email(char *to, char *from, char *subject, char *body) {
    int ret;
    
    // Open the email file
    FILE *fp = fopen("email.txt", "w");
    if (fp == NULL) {
        return -1;
    }
    
    // Write the email header
    fprintf(fp, "To: %s\n", to);
    fprintf(fp, "From: %s\n", from);
    fprintf(fp, "Subject: %s\n", subject);
    fprintf(fp, "\n");
    
    // Write the email body
    fprintf(fp, "%s\n", body);
    
    // Close the email file
    fclose(fp);
    
    // Send the email using the system command
    ret = system("sendEmail -f email.txt -s smtp.example.com");
    
    // Return the result
    return ret;
}

int main() {
    char to[MAX_EMAIL_ADDRESS_LENGTH];
    char from[MAX_EMAIL_ADDRESS_LENGTH];
    char subject[MAX_LINE_LENGTH];
    char body[MAX_EMAIL_BODY_LENGTH];
    char line[MAX_LINE_LENGTH];
    int ret;
    
    // Get the recipient's email address
    printf("To: ");
    fgets(to, MAX_EMAIL_ADDRESS_LENGTH, stdin);
    
    // Get the sender's email address
    printf("From: ");
    fgets(from, MAX_EMAIL_ADDRESS_LENGTH, stdin);
    
    // Get the email subject
    printf("Subject: ");
    fgets(subject, MAX_LINE_LENGTH, stdin);
    
    // Get the email body
    printf("Body: ");
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        strcat(body, line);
    }
    
    // Trim the whitespace from the email body
    trim(body);
    
    // Send the email
    ret = send_email(to, from, subject, body);
    
    // Print the result
    if (ret == 0) {
        printf("Email sent successfully.\n");
    } else {
        printf("Error sending email.\n");
    }
    
    return 0;
}