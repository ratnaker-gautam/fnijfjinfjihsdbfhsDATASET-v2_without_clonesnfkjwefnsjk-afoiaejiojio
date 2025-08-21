//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define USERNAME "your_email@example.com"
#define PASSWORD "your_email_password"
#define SMTP_SERVER "smtp://smtp.example.com:587"
#define EMAIL_FROM "<your_email@example.com>"
#define EMAIL_TO "<recipient_email@example.com>"

void send_email(const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;
    struct curl_slist *headers = NULL;

    curl = curl_easy_init();
    if(curl) {
        // Set the SMTP server and auth
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);

        // Set email details
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, EMAIL_FROM);
        
        // Add the recipient
        recipients = curl_slist_append(recipients, EMAIL_TO);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Prepare the email body
        char email_body[1024];
        snprintf(email_body, sizeof(email_body), "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s",
                 EMAIL_TO, EMAIL_FROM, subject, body);

        // Set the email content
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_body);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        
        // Perform the request
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
}

int main() {
    // The email subject and body come alive
    char subject[128];
    char body[512];

    printf("Welcome to the Mind-Bending Email Sender!\n");
    
    // Input the subject and body creatively
    printf("Enter the subject of your email (a twist of fate):\n");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0;  // Remove newline

    printf("\nCraft your message of mystery and wonder:\n");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0;  // Remove newline

    // The moment of truth, follow the energy and hit send!
    send_email(subject, body);

    printf("\nEmail has been dispatched through the ether!\n");
    
    return 0;
}