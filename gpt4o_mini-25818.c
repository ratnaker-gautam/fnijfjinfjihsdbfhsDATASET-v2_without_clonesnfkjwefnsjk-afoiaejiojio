//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_RECIPIENTS 10
#define BUFFER_SIZE 1024

typedef struct {
    char smtp_server[BUFFER_SIZE];
    char username[BUFFER_SIZE];
    char password[BUFFER_SIZE];
    char from[BUFFER_SIZE];
    char to[MAX_RECIPIENTS][BUFFER_SIZE];
    int recipient_count;
    char subject[BUFFER_SIZE];
    char body[BUFFER_SIZE];
} Email;

void init_email(Email *email) {
    memset(email, 0, sizeof(Email));
    email->recipient_count = 0;
}

void add_recipient(Email *email, const char *recipient) {
    if (email->recipient_count < MAX_RECIPIENTS) {
        strncpy(email->to[email->recipient_count++], recipient, BUFFER_SIZE);
    } else {
        fprintf(stderr, "Maximum number of recipients reached\n");
    }
}

void send_email(const Email *email) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *recipients = NULL;

    char payload[BUFFER_SIZE * 3];

    snprintf(payload, sizeof(payload), "To: %s\r\n"
                                        "From: %s\r\n"
                                        "Subject: %s\r\n"
                                        "\r\n"
                                        "%s",
             email->to[0], email->from, email->subject, email->body);

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, email->smtp_server);
        curl_easy_setopt(curl, CURLOPT_USERNAME, email->username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, email->password);
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, email->from);

        for(int i = 0; i < email->recipient_count; i++) {
            recipients = curl_slist_append(recipients, email->to[i]);
        }
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_READDATA, payload);
        curl_easy_setopt(curl, CURLOPT_INFILESIZE, (long)strlen(payload));

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

int main() {
    Email email;
    init_email(&email);

    printf("Enter the SMTP server (e.g., smtp://smtp.example.com:587): ");
    fgets(email.smtp_server, BUFFER_SIZE, stdin);
    strtok(email.smtp_server, "\n"); // Remove newline character

    printf("Enter your email address: ");
    fgets(email.username, BUFFER_SIZE, stdin);
    strtok(email.username, "\n"); // Remove newline character

    printf("Enter your password: ");
    fgets(email.password, BUFFER_SIZE, stdin);
    strtok(email.password, "\n"); // Remove newline character

    printf("Enter the sender's email address: ");
    fgets(email.from, BUFFER_SIZE, stdin);
    strtok(email.from, "\n"); // Remove newline character

    char recipient[BUFFER_SIZE];
    printf("Enter a recipient email (or type 'done' to finish): ");
    while(1) {
        fgets(recipient, BUFFER_SIZE, stdin);
        strtok(recipient, "\n"); // Remove newline character
        if (strcmp(recipient, "done") == 0) {
            break;
        }
        add_recipient(&email, recipient);
    }

    printf("Enter the email subject: ");
    fgets(email.subject, BUFFER_SIZE, stdin);
    strtok(email.subject, "\n"); // Remove newline character

    printf("Enter the email body: ");
    fgets(email.body, BUFFER_SIZE, stdin);
    strtok(email.body, "\n"); // Remove newline character
    
    send_email(&email);
    
    printf("Email sent successfully!\n");
    return 0;
}