//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define SMTP_SERVER "smtp://smtp.example.com:587" // Replace with your SMTP server
#define USERNAME "your-email@example.com" // Replace with your email
#define PASSWORD "your-password" // Replace with your email password
#define FROM_EMAIL "your-email@example.com" // Replace with your email
#define TO_EMAIL "recipient@example.com" // Replace with recipient's email
#define SUBJECT "Test Email from C Client"
#define BODY "Hello! This is a test email sent from a C email client."

void send_email() {
    CURL *curl;
    CURLcode res;

    struct curl_slist *recipients = NULL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if(curl) {
        // Set SMTP server details
        curl_easy_setopt(curl, CURLOPT_URL, SMTP_SERVER);
        
        // Set authentication details
        curl_easy_setopt(curl, CURLOPT_USERNAME, USERNAME);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASSWORD);
        
        // Set the email 'From' address
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, FROM_EMAIL);

        // Set the recipient's email
        recipients = curl_slist_append(recipients, TO_EMAIL);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Prepare email data
        const char *email_data = 
            "To: " TO_EMAIL "\r\n"
            "From: " FROM_EMAIL "\r\n"
            "Subject: " SUBJECT "\r\n"
            "\r\n"
            BODY "\r\n";

        // Set the email content
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_READDATA, email_data);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        
        // Send the email
        res = curl_easy_perform(curl);
        
        // Check for errors
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Free the recipient list
        curl_slist_free_all(recipients);
        
        // Cleanup
        curl_easy_cleanup(curl);
    }
    
    curl_global_cleanup();
}

int main(int argc, char *argv[]) {
    printf("Starting Email Client...\n");
    
    // Send email
    send_email();
    
    printf("Email has been sent!\n");
    
    return 0;
}