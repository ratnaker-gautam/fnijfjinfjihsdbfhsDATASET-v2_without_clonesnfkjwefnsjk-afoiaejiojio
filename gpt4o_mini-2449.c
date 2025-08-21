//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587"  // Update with your SMTP server
#define USERNAME "your_email@example.com"            // Update with your email
#define PASSWORD "your_password"                      // Update with your email password

void send_email(const char *recipient, const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;

    // Initialize CURL
    curl = curl_easy_init();
    if(curl) {
        struct curl_slist *recipients = NULL;

        // Set SMTP server URL
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);

        // Authenticate
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);

        // Set the sender and recipient
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, USERNAME);
        recipients = curl_slist_append(recipients, recipient);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Set the email content
        char email_body[1024];
        snprintf(email_body, sizeof(email_body),
                 "To: %s\r\n"
                 "From: %s\r\n"
                 "Subject: %s\r\n"
                 "\r\n"
                 "%s\r\n", recipient, USERNAME, subject, body);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_body);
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
    }
}

void receive_email() {
    // This function can be complex due to POP3/IMAP protocols
    // You can use an appropriate library (like libcurl with IMAP) to implement it.
    printf("Receiving emails is not implemented in this example. Please check your email client.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        fprintf(stderr, "Usage: %s <recipient_email> <subject> <body>\n", argv[0]);
        return 1;
    }

    const char *recipient = argv[1];
    const char *subject = argv[2];
    const char *body = argv[3];

    // Send the email
    send_email(recipient, subject, body);

    // (Optional) Receive emails
    receive_email();

    return 0;
}