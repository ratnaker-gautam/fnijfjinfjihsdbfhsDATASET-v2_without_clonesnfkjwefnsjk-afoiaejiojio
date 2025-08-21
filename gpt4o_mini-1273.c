//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_EMAIL_LENGTH 256
#define MAX_PASSWORD_LENGTH 256
#define MAX_SUBJECT_LENGTH 512
#define MAX_BODY_LENGTH 1024
#define MAX_RECIPIENTS 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char recipients[MAX_RECIPIENTS][MAX_EMAIL_LENGTH];
    int recipient_count;
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

void initialize_email(Email *e) {
    memset(e, 0, sizeof(Email));
}

void input_email_data(Email *e) {
    printf("Enter your email: ");
    fgets(e->email, MAX_EMAIL_LENGTH, stdin);
    strtok(e->email, "\n"); // Remove newline

    printf("Enter your password: ");
    fgets(e->password, MAX_PASSWORD_LENGTH, stdin);
    strtok(e->password, "\n"); // Remove newline

    printf("Enter number of recipients: ");
    scanf("%d", &e->recipient_count);
    getchar(); // Clear newline after number input

    for (int i = 0; i < e->recipient_count; i++) {
        printf("Enter email of recipient %d: ", i + 1);
        fgets(e->recipients[i], MAX_EMAIL_LENGTH, stdin);
        strtok(e->recipients[i], "\n"); // Remove newline
    }

    printf("Enter subject: ");
    fgets(e->subject, MAX_SUBJECT_LENGTH, stdin);
    strtok(e->subject, "\n"); // Remove newline

    printf("Enter body: ");
    fgets(e->body, MAX_BODY_LENGTH, stdin);
    strtok(e->body, "\n"); // Remove newline
}

CURL* setup_curl(Email *e) {
    CURL *curl = curl_easy_init();
    if (!curl) {
        fprintf(stderr, "Curl initialization failed! Abandon all hope.\n");
        exit(1);
    }
    return curl;
}

void send_email(CURL *curl, Email *e) {
    struct curl_slist *recipients = NULL;

    for (int i = 0; i < e->recipient_count; i++) {
        recipients = curl_slist_append(recipients, e->recipients[i]);
    }

    curl_easy_setopt(curl, CURLOPT_URL, "smtp://smtp.your-email-provider.com");
    curl_easy_setopt(curl, CURLOPT_USERNAME, e->email);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, e->password);
    
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, e->email);
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    
    // Prepare message payload
    char payload[4096];
    snprintf(payload, sizeof(payload),
             "To: %s\nFrom: %s\nSubject: %s\n\n%s\n",
             e->recipients[0], e->email, e->subject, e->body);
    
    curl_easy_setopt(curl, CURLOPT_READDATA, payload);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    
    CURLcode res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "Send failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Email sent successfully!\n");
    }

    curl_slist_free_all(recipients);
}

void cleanup(CURL *curl) {
    curl_easy_cleanup(curl);
}

int main() {
    Email email;
    initialize_email(&email);
    
    puts("Gathering the secrets of the digital winds...");
    input_email_data(&email);
    
    CURL *curl = setup_curl(&email);
    send_email(curl, &email);
    
    cleanup(curl);
    return 0;
}