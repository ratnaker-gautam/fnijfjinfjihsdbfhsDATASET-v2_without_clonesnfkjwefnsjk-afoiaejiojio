//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>

#define EMAIL_BUFFER_SIZE 1024

typedef struct {
    char sender[EMAIL_BUFFER_SIZE];
    char recipient[EMAIL_BUFFER_SIZE];
    char subject[EMAIL_BUFFER_SIZE];
    char body[EMAIL_BUFFER_SIZE];
} Email;

void prompt_email_details(Email *email) {
    printf("Enter sender email: ");
    fgets(email->sender, EMAIL_BUFFER_SIZE, stdin);
    email->sender[strcspn(email->sender, "\n")] = 0; // Remove newline

    printf("Enter recipient email: ");
    fgets(email->recipient, EMAIL_BUFFER_SIZE, stdin);
    email->recipient[strcspn(email->recipient, "\n")] = 0;

    printf("Enter email subject: ");
    fgets(email->subject, EMAIL_BUFFER_SIZE, stdin);
    email->subject[strcspn(email->subject, "\n")] = 0;

    printf("Enter email body: ");
    fgets(email->body, EMAIL_BUFFER_SIZE, stdin);
    email->body[strcspn(email->body, "\n")] = 0;
}

void send_email(const Email *email) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Set email details and SMTP server
        curl_easy_setopt(curl, CURLOPT_USERNAME, "your_email@example.com"); // Replace with your email
        curl_easy_setopt(curl, CURLOPT_PASSWORD, "your_password"); // Replace with your password
        curl_easy_setopt(curl, CURLOPT_URL, "smtp://smtp.example.com:587"); // Replace with your SMTP server
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);

        // Set email sender and recipient
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, email->sender);
        recipients = curl_slist_append(recipients, email->recipient);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

        // Set email subject and body
        char payload[EMAIL_BUFFER_SIZE * 2];
        snprintf(payload, sizeof(payload), "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s", 
                 email->recipient, email->sender, email->subject, email->body);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, payload);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // Send the email
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Email sent successfully!\n");
        }

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

int main() {
    Email email;
    char choice;

    do {
        printf("\n--- Simple Email Client ---\n");
        prompt_email_details(&email);
        send_email(&email);
        
        printf("Do you want to send another email? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // clear input buffer
    } while (choice == 'y' || choice == 'Y');

    printf("Exiting the email client.\n");
    return 0;
}