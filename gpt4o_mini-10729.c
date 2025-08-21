//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <curl/curl.h>

#define MAX_EMAIL 100

// Structure to hold email data
typedef struct {
    char from[MAX_EMAIL];
    char to[MAX_EMAIL];
    char subject[MAX_EMAIL];
    char body[MAX_EMAIL];
} Email;

// Function to initialize an Email structure
Email initialize_email(const char* from, const char* to, const char* subject, const char* body) {
    Email email;
    strncpy(email.from, from, MAX_EMAIL);
    strncpy(email.to, to, MAX_EMAIL);
    strncpy(email.subject, subject, MAX_EMAIL);
    strncpy(email.body, body, MAX_EMAIL);
    return email;
}

// Function to send email using SMTP
CURLcode send_email(Email email, const char* smtp_server, const char* username, const char* password) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if (curl) {
        struct curl_slist *recipients = NULL;
        char message[1024];

        // Creating email message
        snprintf(message, sizeof(message),
                "From: %s\r\n"
                "To: %s\r\n"
                "Subject: %s\r\n\r\n"
                "%s",
                email.from, email.to, email.subject, email.body);

        // Set SMTP server credentials
        curl_easy_setopt(curl, CURLOPT_URL, smtp_server);
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        
        // Set email data
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, email.from);
        recipients = curl_slist_append(recipients, email.to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Process the email sending
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_READDATA, message);
        curl_easy_setopt(curl, CURLOPT_INFILESIZE, (long)strlen(message));
        
        // Send the email
        res = curl_easy_perform(curl);
        
        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
        
        return res;
    }
    return CURLE_FAILED_INIT;
}

// Main function to interact with the user
int main(void) {
    char smtp_server[MAX_EMAIL];
    char username[MAX_EMAIL];
    char password[MAX_EMAIL];
    char to[MAX_EMAIL];
    char subject[MAX_EMAIL];
    char body[MAX_EMAIL];

    printf("Welcome to the Energetic C Email Client!\n");
    printf("Let's get started with sending an email!\n");

    // User inputs
    printf("Enter the SMTP server (e.g. smtp://smtp.example.com): ");
    fgets(smtp_server, MAX_EMAIL, stdin);
    smtp_server[strcspn(smtp_server, "\n")] = 0; // Remove newline character

    printf("Enter your email username: ");
    fgets(username, MAX_EMAIL, stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Enter your email password: ");
    fgets(password, MAX_EMAIL, stdin);
    password[strcspn(password, "\n")] = 0;

    printf("Enter recipient email: ");
    fgets(to, MAX_EMAIL, stdin);
    to[strcspn(to, "\n")] = 0;

    printf("Enter email subject: ");
    fgets(subject, MAX_EMAIL, stdin);
    subject[strcspn(subject, "\n")] = 0;

    printf("Enter email body: ");
    fgets(body, MAX_EMAIL, stdin);
    body[strcspn(body, "\n")] = 0;

    // Initialize and send email
    Email email = initialize_email(username, to, subject, body);
    
    CURLcode res = send_email(email, smtp_server, username, password);
    if (res != CURLE_OK) {
        fprintf(stderr, "Email failed to send: %s\n", curl_easy_strerror(res));
    } else {
        printf("Yay! Your email has been sent successfully!\n");
    }

    return 0;
}