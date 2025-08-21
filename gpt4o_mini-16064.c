//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587"
#define USERNAME "your_email@example.com"
#define PASSWORD "your_password"

void send_email(const char* to_email, const char* subject, const char* body) {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    // Initialize CURL
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Set the SMTP URL
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        
        // Set the username and password for authentication
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
        
        // Set email headers
        char from_header[256];
        snprintf(from_header, sizeof(from_header), "From: %s", USERNAME);
        curl_slist_append(recipients, from_header);
        
        char to_header[256];
        snprintf(to_header, sizeof(to_header), "To: %s", to_email);
        recipients = curl_slist_append(recipients, to_header);
        
        char subject_header[256];
        snprintf(subject_header, sizeof(subject_header), "Subject: %s", subject);
        recipients = curl_slist_append(recipients, subject_header);
        
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, recipients);
        
        // Set the email body
        curl_easy_setopt(curl, CURLOPT_READDATA, body);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        
        // Send the email
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Free the list of recipients
        curl_slist_free_all(recipients);

        // Clean up
        curl_easy_cleanup(curl);
    }

    // Global cleanup
    curl_global_cleanup();
}

int main() {
    char to[256];
    char subject[256];
    char body[1024];

    printf("Welcome to the Simple Email Client!\n");
    
    // Get email details from user
    printf("Enter recipient email: ");
    fgets(to, sizeof(to), stdin);
    to[strcspn(to, "\n")] = 0; // Remove newline character

    printf("Enter email subject: ");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = 0; // Remove newline character

    printf("Enter email body (end with a single dot on a new line):\n");
    
    // Read body until a dot (.) is entered on a new line
    strcpy(body, "");
    char line[256];
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, ".\n") == 0) break; // Exit on single dot
        strcat(body, line);
    }

    // Send the email
    send_email(to, subject, body);

    printf("Email sent successfully to %s!\n", to);
    return 0;
}