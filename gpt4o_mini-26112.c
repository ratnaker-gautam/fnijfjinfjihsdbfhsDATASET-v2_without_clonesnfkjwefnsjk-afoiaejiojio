//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

void ftp_list_files(const char* url, const char* username, const char* password, int indent);

size_t write_callback(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    fprintf(stream, "%.*s", (int)(size * nmemb), (char*)ptr);
    return size * nmemb;
}

void ftp_list_files_recursively(const char* url, const char* username, const char* password, int indent) {
    CURL *curl;
    CURLcode res;
    char auth[256];
    
    sprintf(auth, "%s:%s", username, password);

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if(curl) {
        struct curl_slist *headerlist = NULL;
        headerlist = curl_slist_append(headerlist, "List-Directory: true");

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_USERPWD, auth);
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerlist);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        
        // Set verbose for debugging
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
        
        // Perform the request
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_slist_free_all(headerlist);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

void ftp_list_files(const char* url, const char* username, const char* password, int indent) {
    // Indentation for output
    for(int i = 0; i < indent; i++) {
        printf("  ");
    }

    printf("Listing files for: %s\n", url);
    
    ftp_list_files_recursively(url, username, password, indent);
    
    // Here, we must simulate navigating to subdirectories
    char subdirectory[256];
    sprintf(subdirectory, "%s/subfolder1/", url); // Simulates a sub-directory - modify as needed
    ftp_list_files(subdirectory, username, password, indent + 1);

    sprintf(subdirectory, "%s/subfolder2/", url); // Another simulated sub-directory
    ftp_list_files(subdirectory, username, password, indent + 1);
}

int main(int argc, char *argv[]) {
    if(argc != 4) {
        fprintf(stderr, "Usage: %s <ftp_url> <username> <password>\n", argv[0]);
        return 1;
    }

    const char* url = argv[1];
    const char* username = argv[2];
    const char* password = argv[3];

    ftp_list_files(url, username, password, 0);

    return 0;
}