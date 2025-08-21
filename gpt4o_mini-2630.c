//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define IMAP_SERVER "imap.example.com" // Replace with your IMAP server
#define USERNAME "your_username"         // Replace with your email username
#define PASSWORD "your_password"         // Replace with your email password
#define MAX_EMAILS 100                   // Maximum number of emails to fetch

// Structure to hold fetched email headers
struct email_header {
    char *data;
    size_t size;
};

// Callback function to gather the response data
size_t WriteCallback(void *contents, size_t size, size_t nmemb, struct email_header *header) {
    size_t total_size = size * nmemb;
    header->data = realloc(header->data, header->size + total_size + 1);
    if (header->data == NULL) {
        printf("Not enough memory to hold email header.\n");
        return 0;
    }
    memcpy(&(header->data[header->size]), contents, total_size);
    header->size += total_size;
    header->data[header->size] = '\0'; // Null-terminate the string

    return total_size;
}

// Function to fetch email headers
void fetch_email_headers(CURL *curl, const char *folder) {
    struct email_header header;
    header.data = malloc(1); // Initial memory allocation
    header.size = 0;

    curl_easy_setopt(curl, CURLOPT_URL, IMAP_SERVER);
    curl_easy_setopt(curl, CURLOPT_USERPWD, USERNAME ":" PASSWORD);
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &header);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    // Set the IMAP command to list headers
    char imap_command[256];
    snprintf(imap_command, sizeof(imap_command), "SELECT \"%s\"\r\nFETCH 1:* (BODY[HEADER])\r\n", folder);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, imap_command);

    // Perform the request
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Email Headers:\n%s\n", header.data); // Print fetched headers
    }

    // Cleanup
    free(header.data);
}

int main(void) {
    CURL *curl;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl) {
        // Set the IMAP account details
        curl_easy_setopt(curl, CURLOPT_MAIL_FROM, USERNAME);

        // Fetch headers from the inbox folder
        fetch_email_headers(curl, "INBOX");

        // Clean up
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Could not initialize curl.\n");
    }

    // Global curl cleanup
    curl_global_cleanup();
    return 0;
}