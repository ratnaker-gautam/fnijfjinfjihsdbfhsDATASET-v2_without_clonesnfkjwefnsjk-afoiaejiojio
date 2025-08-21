//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

/* Function prototypes */
void list_mail_folders(CURL *curl);

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s <IMAP Server> <Username> <Password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *imap_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    CURL *curl;
    CURLcode res;

    /* Initialize a CURL session */
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        /* Set options */
        char url[256];
        snprintf(url, sizeof(url), "imaps://%s/INBOX", imap_server);
        
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERNAME, username);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
        
        /* Enabling SSL */
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        
        /* This function will handle the mail folder listing */
        list_mail_folders(curl);
        
        /* Clean up CURL */
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL\n");
        return EXIT_FAILURE;
    }

    /* Clean up global resources */
    curl_global_cleanup();
    
    return EXIT_SUCCESS;
}

void list_mail_folders(CURL *curl) {
    CURLcode res;
    struct curl_slist *folders = NULL;

    /* Set the list of folders */
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "LIST \"\" \"*\"");
        
    /* Perform the request, curling up for mail folder listing! */
    res = curl_easy_perform(curl);
    
    /* Check for errors */
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    } else {
        printf("Successfully listed folders! Exciting, isn't it?\n");
    }

    /* Empty the folder list and cleanup */
    curl_slist_free_all(folders);
}