//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define EMAIL_SUBJECT "Subject: Test Email from C Email Client\r\n"
#define EMAIL_BODY "This is a test email sent from a C program using libcurl.\r\n"

// Function to send an email using SMTP
void send_email(const char *smtp_server, const char *from, const char *to, const char *username, const char *password) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *recipients = NULL;

    // Initialize a CURL session
    curl = curl_easy_init();

    if(curl) {
        // Set CURL options
        curl_easy_setopt(curl, CURLOPT_URL, smtp_server);
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from);

        // Add the recipient
        recipients = curl_slist_append(recipients, to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Set the email content
        char message[1024];
        snprintf(message, sizeof(message), EMAIL_SUBJECT "To: %s\r\nFrom: %s\r\n\r\n%s", to, from, EMAIL_BODY);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_READDATA, message);

        // Authentication
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);

        // Enable verbose output for debugging
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

        // Perform the email sending operation
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
    }
}

int main(void) {
    const char *smtp_server = "smtp://smtp.example.com:587"; // Example SMTP server
    const char *from = "your_email@example.com"; // Sender's email
    const char *to = "recipient@example.com"; // Recipient's email
    const char *username = "your_email@example.com"; // SMTP username
    const char *password = "your_password"; // SMTP password

    // Send the email
    send_email(smtp_server, from, to, username, password);

    return 0;
}