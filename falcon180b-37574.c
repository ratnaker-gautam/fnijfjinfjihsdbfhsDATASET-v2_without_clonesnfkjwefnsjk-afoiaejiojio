//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_URL_SIZE 1024

// Callback function for writing response to file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function to download file using curl
void *download_file(void *arg) {
    char url[MAX_URL_SIZE];
    FILE *file;
    CURL *curl;
    CURLcode res;

    strcpy(url, (char *) arg);

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        // Set URL to download
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // Set callback function for writing response to file
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);

        // Open file for writing
        file = fopen("download.txt", "wb");
        if(!file) {
            printf("Error opening file\n");
            exit(1);
        }

        // Set file pointer for writing
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        // Perform download
        res = curl_easy_perform(curl);

        // Check for errors
        if(res!= CURLE_OK) {
            printf("Error downloading file: %s\n", curl_easy_strerror(res));
        } else {
            printf("File downloaded successfully\n");
        }

        // Close file
        fclose(file);

        // Cleanup curl
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return NULL;
}

int main() {
    pthread_t thread_id;

    // URL to download
    char url[MAX_URL_SIZE] = "http://example.com/file.txt";

    // Create thread for downloading file
    pthread_create(&thread_id, NULL, download_file, (void *) url);

    // Wait for thread to finish
    pthread_join(thread_id, NULL);

    return 0;
}