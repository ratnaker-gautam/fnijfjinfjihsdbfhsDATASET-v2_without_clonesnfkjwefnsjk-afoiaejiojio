//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587"  // Replace with your SMTP server
#define USERNAME "your_email@example.com"           // Replace with your email
#define PASSWORD "your_password"                     // Replace with your password

void send_email(const char *to, const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    // Initialize CURL
    curl = curl_easy_init();
    if(curl) {
        // Set SMTP server
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);

        // Enable username and password authentication
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);

        // Set the sender and recipient
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, USERNAME);
        recipients = curl_slist_append(recipients, to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Set the content of the email
        char email_body[1024];
        snprintf(email_body, sizeof(email_body),
                 "To: %s\r\n"
                 "From: %s\r\n"
                 "Subject: %s\r\n"
                 "\r\n"
                 "%s\r\n",
                 to, USERNAME, subject, body);
        
        curl_easy_setopt(curl, CURLOPT_READDATA, email_body);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // Perform the email sending operation
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
    }
}

int main() {
    char to[256];
    char subject[256];
    char body[1024];

    // Get email details from user
    printf("Enter recipient email address: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter body of the email: ");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove newline character

    // Send the email
    send_email(to, subject, body);

    printf("Email sent successfully!\n");

    return 0;
}