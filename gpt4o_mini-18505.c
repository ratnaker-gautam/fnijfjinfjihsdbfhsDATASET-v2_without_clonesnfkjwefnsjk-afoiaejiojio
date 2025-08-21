//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_SUBJECT_LENGTH 256
#define MAX_BODY_LENGTH 1024

void send_email(const char *smtp_server, const char *username, const char *password,
                const char *to_email, const char *subject, const char *body) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *recipients = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, smtp_server);
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);

        // Set the email data
        char payload[MAX_SUBJECT_LENGTH + MAX_BODY_LENGTH + MAX_EMAIL_LENGTH * 2];
        snprintf(payload, sizeof(payload),
            "To: %s\r\n"
            "From: %s\r\n"
            "Subject: %s\r\n"
            "\r\n"
            "%s\r\n", 
            to_email, username, subject, body);
        
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, username);
        recipients = curl_slist_append(recipients, to_email);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, payload);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

        // Send the email
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

void receive_email(const char *pop_host, const char *username, const char *password) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        char url[MAX_EMAIL_LENGTH + 20];
        snprintf(url, sizeof(url), "pop3://%s", pop_host);

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout); // Output to stdout
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        
        // Fetch emails
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    char smtp_server[MAX_EMAIL_LENGTH];
    char pop_server[MAX_EMAIL_LENGTH];
    char username[MAX_EMAIL_LENGTH];
    char password[MAX_EMAIL_LENGTH];
    char to_email[MAX_EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    
    printf("Welcome to the C Email Client!\n");

    // Gather SMTP details
    printf("Enter SMTP Server (e.g., smtp://smtp.example.com): ");
    fgets(smtp_server, sizeof(smtp_server), stdin);
    smtp_server[strcspn(smtp_server, "\n")] = 0;  // Remove newline

    printf("Enter POP Server (e.g., pop3://pop.example.com): ");
    fgets(pop_server, sizeof(pop_server), stdin);
    pop_server[strcspn(pop_server, "\n")] = 0;

    printf("Enter your email username (e.g., example@example.com): ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Enter your email password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    // Sending email
    printf("Enter recipient email: ");
    fgets(to_email, sizeof(to_email), stdin);
    to_email[strcspn(to_email, "\n")] = 0;

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0;

    printf("Enter email body: ");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = 0;

    // Send email
    send_email(smtp_server, username, password, to_email, subject, body);
    printf("Email sent to %s!\n", to_email);

    // Receive emails
    printf("Fetching emails from POP server...\n");
    receive_email(pop_server, username, password);

    return 0;
}