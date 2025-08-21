//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAIL_LEN 100
#define MAX_SUBJECT_LEN 100
#define MAX_BODY_LEN 500

struct email_config {
    char smtp_server[100];
    char username[100];
    char password[100];
    char from[MAX_EMAIL_LEN];
    char to[MAX_EMAIL_LEN];
    char subject[MAX_SUBJECT_LEN];
    char body[MAX_BODY_LEN];
};

void init_email_config(struct email_config *config) {
    snprintf(config->smtp_server, sizeof(config->smtp_server), "smtp://smtp.example.com:587");
    snprintf(config->username, sizeof(config->username), "your_email@example.com");
    snprintf(config->password, sizeof(config->password), "your_password");
    snprintf(config->from, sizeof(config->from), "your_email@example.com");
    snprintf(config->to, sizeof(config->to), "recipient@example.com");
    snprintf(config->subject, sizeof(config->subject), "Hello from C Email Client");
    snprintf(config->body, sizeof(config->body), "This is a test email sent from a C program. Thank you for using this email client!");
}

void send_email(struct email_config *config) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        struct curl_slist *recipients = NULL;
        
        curl_easy_setopt(curl, CURLOPT_URL, config->smtp_server);
        curl_easy_setopt(curl, CURLOPT_USERNAME, config->username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, config->password);
        
        // Set email headers
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, config->from);
        recipients = curl_slist_append(recipients, config->to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Construct the email body
        char email_body[1024];
        snprintf(email_body, sizeof(email_body), "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s",
                 config->to, config->from, config->subject, config->body);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_body);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
        
        // Perform the sending of the email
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

int main(void) {
    struct email_config config;

    // Initialize email configuration
    init_email_config(&config);
    
    // Send the email
    send_email(&config);

    return 0;
}