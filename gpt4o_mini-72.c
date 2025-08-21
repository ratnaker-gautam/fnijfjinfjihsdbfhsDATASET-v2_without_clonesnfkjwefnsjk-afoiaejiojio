//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Email credentials and settings
#define SMTP_SERVER "smtp://smtp.example.com:587"
#define EMAIL_FROM "youremail@example.com"
#define EMAIL_TO "recipient@example.com"
#define EMAIL_USERNAME "youremail@example.com"
#define EMAIL_PASSWORD "yourpassword"

void send_email(const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *recipients = NULL;

    // Initialize CURL
    curl = curl_easy_init();
    if (curl) {
        // Set the email sender
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        curl_easy_setopt(curl, CURLOPT_USERNAME, EMAIL_USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, EMAIL_PASSWORD);
        
        // Specify the email sender and recipient
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, EMAIL_FROM);
        recipients = curl_slist_append(recipients, EMAIL_TO);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Construct the email content
        char email_data[1024];
        snprintf(email_data, sizeof(email_data),
                 "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s\r\n",
                 EMAIL_TO, EMAIL_FROM, subject, body);

        // Set the email data
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, email_data);

        // Perform the email send operation
        res = curl_easy_perform(curl);

        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Clean up
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
}

int main() {
    char subject[100];
    char body[512];

    // User input for subject and body
    printf("Enter the email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove the newline character

    printf("Enter the email body:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0; // Remove the newline character

    // Send the email
    send_email(subject, body);

    printf("Email sent successfully!\n");

    return 0;
}