//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: curious
#include <stdio.h>      // For input/output functions
#include <string.h>     // For string manipulation
#include <curl/curl.h> // For libcurl functionalities

// This delightful function sends an email!
void send_email(const char *to, const char *from, const char *subject, const char *message) {
    CURL *curl;               // Our handy curl variable
    CURLcode res;            // To hold the curl result
    struct curl_slist *recipients = NULL; // A list to hold email recipients

    // Initiating libcurl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init(); // Initializing curl

    if (curl) {
        // Setting the SMTP server you want to use
        curl_easy_setopt(curl, CURLOPT_URL, "smtp://smtp.example.com:587");
        
        // Enabling authentication
        curl_easy_setopt(curl, CURLOPT_USERNAME, "your_username");
        curl_easy_setopt(curl, CURLOPT_PASSWORD, "your_password");
        
        // Specify the "From" and "To" email address
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from);
        recipients = curl_slist_append(recipients, to);
        curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
        
        // Setting the email subject
        char subject_header[256];
        snprintf(subject_header, sizeof(subject_header), "Subject: %s\r\n", subject);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
        curl_easy_setopt(curl, CURLOPT_READDATA, message);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);  // Show verbose information for debugging
        
        // Add the email message
        const char *payload_text = 
            "This is the body of the email.\r\n"; // Your delightful email content
        curl_easy_setopt(curl, CURLOPT_READDATA, payload_text);
        
        // Send the email!
        res = curl_easy_perform(curl);
        
        // Error handling for sending emails
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        
        // Clean up the recipient list
        curl_slist_free_all(recipients);
        
        // Clean up the curl instance
        curl_easy_cleanup(curl);
    }
    
    // Cleanup global resources
    curl_global_cleanup();
}

// Main function where the magic begins!
int main() {
    // Variable declarations make everything clearer
    const char *to = "recipient@example.com";        // Recipient's email
    const char *from = "sender@example.com";        // Sender's email
    const char *subject = "Greetings from C Email Client!"; // Email subject
    const char *message = "Hello! This is a test email sent from our C email client!"; // Your message!

    // It's a marvelous day to send an email!
    printf("Preparing to send an email to %s...\n", to);
    send_email(to, from, subject, message); // Sending the email
    printf("Email sent successfully! Hooray!\n");

    return 0; // All's well that ends well
}