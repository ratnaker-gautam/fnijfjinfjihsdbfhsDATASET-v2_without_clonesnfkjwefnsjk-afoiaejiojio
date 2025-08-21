//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587" // Change this to your SMTP server
#define USERNAME    "your_email@example.com"      // Your email address
#define PASSWORD    "your_password"                // Your email password

void send_email(const char *to, const char *subject, const char *message) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);

        // Set the username and password
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);

        // Set the sender email 
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, USERNAME);

        // Add the recipient
        recipients = curl_slist_append(recipients, to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Set the email subject and body
        char email_body[512];
        snprintf(email_body, sizeof(email_body),
                 "To: %s\r\n"
                 "From: %s\r\n"
                 "Subject: %s\r\n\r\n"
                 "%s\r\n", to, USERNAME, subject, message);

        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_body);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // Perform the email sending
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Clean up
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    const char *to = "recipient@example.com"; // Change this to the recipient's email address
    const char *subject = "Greetings from C Email Client";
    const char *message = "Hello!\n\nThis is a test email sent using a C program.";

    printf("Sending email to %s...\n", to);
    send_email(to, subject, message);
    printf("Email sent successfully!\n");

    return 0;
}