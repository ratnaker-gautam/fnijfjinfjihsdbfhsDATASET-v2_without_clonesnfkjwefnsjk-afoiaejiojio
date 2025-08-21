//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587"
#define USERNAME "your_email@example.com"
#define PASSWORD "your_password"
#define FROM "from@example.com"

// Function to send an email
int send_email(const char *to, const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *recipients = NULL;
    
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);

        // Set the email headers
        char email_data[512];
        snprintf(email_data, sizeof(email_data),
                 "From: %s\r\n"
                 "To: %s\r\n"
                 "Subject: %s\r\n"
                 "\r\n"
                 "%s",
                 FROM, to, subject, body);

        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, FROM);
        recipients = curl_slist_append(recipients, to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Send the email
        curl_easy_setopt(curl, CURLOPT_READDATA, email_data);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // Perform the operation
        res = curl_easy_perform(curl);

        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
    return (res == CURLE_OK) ? 0 : 1;
}

int main() {
    char to[100], subject[100], body[500];

    // Welcome message
    printf("Welcome to the Simple Email Client\n");
    
    // Gather email information
    printf("Enter recipient email: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0;

    printf("Enter email body:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0;

    // Send the email
    if (send_email(to, subject, body) == 0) {
        printf("Email sent successfully to %s!\n", to);
    } else {
        printf("Failed to send email.\n");
    }

    return 0;
}