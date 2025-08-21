//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587" // Adjust to your SMTP server
#define SENDER_EMAIL "your_email@example.com"      // Replace with your email
#define SENDER_PASSWORD "your_password"            // Replace with your password
#define RECIPIENT_EMAIL "recipient@example.com"    // Replace with recipient email

void send_email(const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        struct curl_slist *recipients = NULL;

        /* Set the URL for the SMTP server */
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        
        /* Authentication */
        curl_easy_setopt(curl, CURLOPT_USERNAME, SENDER_EMAIL);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, SENDER_PASSWORD);

        /* Sender and recipient */
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, SENDER_EMAIL);
        recipients = curl_slist_append(recipients, RECIPIENT_EMAIL);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        /* Set email subject and body */
        char *email_payload;
        int email_len = snprintf(NULL, 0, "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s\r\n", RECIPIENT_EMAIL, SENDER_EMAIL, subject, body);
        email_payload = malloc(email_len + 1);
        snprintf(email_payload, email_len + 1, "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s\r\n", RECIPIENT_EMAIL, SENDER_EMAIL, subject, body);

        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_payload);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        
        /* Sending email */
        res = curl_easy_perform(curl);

        /* Check for errors */
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        /* Clean up */
        free(email_payload);
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
}

int main() {
    char subject[100];
    char body[500];

    printf("Simple Email Client\n");
    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter email body:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove newline character

    send_email(subject, body);
    printf("Email sent successfully!\n");

    return 0;
}