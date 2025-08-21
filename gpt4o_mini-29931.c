//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp.example.com" // Replace with your SMTP server
#define USERNAME "your_email@example.com" // Replace with your email
#define PASSWORD "your_password" // Replace with your email password

void send_email(const char *to_email, const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);

        // Set the sender and recipient
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, USERNAME);
        
        recipients = curl_slist_append(recipients, to_email);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Set email data
        char email_data[512];
        snprintf(email_data, sizeof(email_data),
                 "To: %s\r\n"
                 "From: %s\r\n"
                 "Subject: %s\r\n"
                 "\r\n"
                 "%s\r\n", 
                 to_email, USERNAME, subject, body);

        curl_easy_setopt(curl, CURLOPT_READDATA, email_data);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // Send email
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

int main() {
    char to_email[100];
    char subject[100];
    char body[512];

    printf("Welcome to Email Client!\n");
    
    // Get recipient email
    printf("Enter recipient email: ");
    fgets(to_email, sizeof(to_email), stdin);
    strtok(to_email, "\n"); // Remove the newline character

    // Get email subject
    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    strtok(subject, "\n"); // Remove the newline character

    // Get email body
    printf("Enter email body:\n");
    fgets(body, sizeof(body), stdin);
    strtok(body, "\n"); // Remove the newline character

    // Send the email
    send_email(to_email, subject, body);

    printf("Email sent successfully!\n");
    
    return 0;
}