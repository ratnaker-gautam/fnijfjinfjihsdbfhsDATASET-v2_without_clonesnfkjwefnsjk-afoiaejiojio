//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h> // Make sure libcurl is installed!

#define MAX_RECIPIENTS 10
#define BUFFER_SIZE 1024

// Struct for email details
typedef struct Email {
    char sender[BUFFER_SIZE];
    char recipients[MAX_RECIPIENTS][BUFFER_SIZE];
    char subject[BUFFER_SIZE];
    char body[BUFFER_SIZE];
} Email;

// Function to send an email with curl
void send_email(Email *email) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    printf("\nSending email from: %s\n", email->sender);
    printf("Subject: %s\n", email->subject);
    printf("Sending to: ");
    for (int i = 0; i < MAX_RECIPIENTS; i++) {
        if (strlen(email->recipients[i]) > 0) {
            printf("%s ", email->recipients[i]);
            recipients = curl_slist_append(recipients, email->recipients[i]);
        }
    }
    printf("\n\n");

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_USERNAME, email->sender);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, "password"); // Change this to a secure input

        curl_easy_setopt(curl, CURLOPT_URL, "smtp://smtp.your-email-provider.com:587");
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, email->sender);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Create the actual email.
        char email_body[BUFFER_SIZE * 2];
        snprintf(email_body, sizeof(email_body), "To: %s\r\nFrom: %s\r\nSubject: %s\r\n\r\n%s",
                 email->recipients[0], email->sender, email->subject, email->body);
        
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_body);
        curl_easy_setopt(curl, CURLOPT_INFILESIZE, (long)strlen(email_body));
        
        // Perform the request and get the result
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_slist_free_all(recipients);
        curl_easy_cleanup(curl);
    }
}

// Function to take input for Email
void get_email_input(Email *email) {
    printf("Enter sender's email: ");
    fgets(email->sender, BUFFER_SIZE, stdin);
    email->sender[strcspn(email->sender, "\n")] = '\0'; // Removing trailing newline

    printf("Enter recipient emails (comma separated): ");
    fgets(email->recipients[0], BUFFER_SIZE, stdin);
    
    char *token = strtok(email->recipients[0], ",");
    int count = 0;
    while (token && count < MAX_RECIPIENTS) {
        strcpy(email->recipients[count++], token);
        token = strtok(NULL, ",");
    }

    printf("Enter subject: ");
    fgets(email->subject, BUFFER_SIZE, stdin);
    email->subject[strcspn(email->subject, "\n")] = '\0'; // Removing trailing newline

    printf("Enter email body: ");
    fgets(email->body, BUFFER_SIZE, stdin);
    email->body[strcspn(email->body, "\n")] = '\0'; // Removing trailing newline
}

int main() {
    printf("Welcome to the Funky Email Client!\n");
    printf("Let's send an email with a twist!\n\n");
    
    Email email;
    get_email_input(&email);
    send_email(&email);

    printf("\nEmail sent! Thank you for using the Funky Email Client! Have a fantastic day!\n");
    return 0;
}