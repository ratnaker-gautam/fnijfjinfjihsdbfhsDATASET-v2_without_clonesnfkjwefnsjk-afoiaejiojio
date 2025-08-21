//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 500

// Function to send an email
void send_email(const char *to_email, const char *from_email, const char *subject, const char *body, const char *smtp_server, const char *username, const char *password) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        struct curl_slist *recipients = NULL;

        // Set the SMTP URL
        curl_easy_setopt(curl, CURLOPT_URL, smtp_server);
        
        // Provide the authentication details
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        
        // Set the email sender and recipient
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from_email);
        recipients = curl_slist_append(recipients, to_email);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // The email message
        char email_message[1024];
        snprintf(email_message, sizeof(email_message), "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s", to_email, from_email, subject, body);
        
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_message);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        
        // Send the email
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Clean up
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize curl\n");
    }
}

int main() {
    // Input variables for email parameters
    char to_email[MAX_EMAIL_LENGTH];
    char from_email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    char smtp_server[MAX_EMAIL_LENGTH];
    char username[MAX_EMAIL_LENGTH];
    char password[MAX_EMAIL_LENGTH];

    // Prompt user for input
    printf("Enter SMTP server (e.g., smtp://smtp.example.com:587): ");
    fgets(smtp_server, sizeof(smtp_server), stdin);
    strtok(smtp_server, "\n"); // Remove trailing newline

    printf("Enter your email address: ");
    fgets(from_email, sizeof(from_email), stdin);
    strtok(from_email, "\n");

    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    strtok(username, "\n");

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    strtok(password, "\n");

    printf("Enter recipient's email address: ");
    fgets(to_email, sizeof(to_email), stdin);
    strtok(to_email, "\n");

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n");

    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);
    strtok(body, "\n");

    // Send the email
    send_email(to_email, from_email, subject, body, smtp_server, username, password);

    printf("Email sent successfully!\n");
    return 0;
}