//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define FTP_SERVER "ftp://example.com"
#define USERNAME "your_username"
#define PASSWORD "your_password"

static size_t write_callback(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

void list_files(CURL *curl) {
    curl_easy_setopt(curl, CURLOPT_URL, FTP_SERVER);
    curl_easy_setopt(curl, CURLOPT_USERPWD, USERNAME ":" PASSWORD);
    curl_easy_setopt(curl, CURLOPT_DIRLISTONLY, 1L);
    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }
}

void download_file(CURL *curl, const char *filename) {
    char url[256];
    snprintf(url, sizeof(url), "%s/%s", FTP_SERVER, filename);
    
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file for writing");
        return;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
    curl_easy_setopt(curl, CURLOPT_USERPWD, USERNAME ":" PASSWORD);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    }

    fclose(file);
}

int main() {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        printf("Connecting to FTP server: %s\n", FTP_SERVER);

        // List files on the server
        printf("Listing files:\n");
        list_files(curl);

        // Prompt for a filename to download
        char filename[100];
        printf("Enter the filename to download: ");
        scanf("%99s", filename);

        // Download the selected file
        printf("Downloading %s...\n", filename);
        download_file(curl, filename);
        
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Error initializing CURL\n");
    }

    curl_global_cleanup();
    return 0;
}