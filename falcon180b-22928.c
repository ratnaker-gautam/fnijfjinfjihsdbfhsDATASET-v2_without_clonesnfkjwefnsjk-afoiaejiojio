//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

#define BUFFER_SIZE 1024
#define TIMEOUT 10

// Callback function for writing data to file
size_t write_data(void* buffer, size_t size, size_t nmemb, void* userp) {
    FILE* file = (FILE*)userp;
    size_t written = fwrite(buffer, size, nmemb, file);
    return written;
}

// Function to check if website is up
int check_website(char* url) {
    CURL* curl;
    FILE* file;
    CURLcode res;

    curl = curl_easy_init();
    if (curl) {
        file = fopen("response.txt", "wb");
        if (file) {
            curl_easy_setopt(curl, CURLOPT_URL, url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
            res = curl_easy_perform(curl);

            if (res == CURLE_OK) {
                printf("Website is up!\n");
                fclose(file);
                remove("response.txt");
                return 1;
            } else {
                printf("Website is down.\n");
                fclose(file);
                remove("response.txt");
                return 0;
            }
        } else {
            printf("Failed to open file.\n");
            curl_easy_cleanup(curl);
            return 0;
        }
    } else {
        printf("Failed to initialize curl.\n");
        return 0;
    }
}

// Function to run the program
void* run_program(void* arg) {
    char* url = (char*) arg;
    int interval = 60; // seconds

    while (1) {
        check_website(url);
        sleep(interval);
    }

    return NULL;
}

int main(int argc, char** argv) {
    pthread_t thread_id;
    char* url = argv[1];

    // Check if URL is provided
    if (argc < 2) {
        printf("Please provide a URL.\n");
        return 1;
    }

    // Start thread
    pthread_create(&thread_id, NULL, run_program, (void*) url);

    // Wait for thread to finish
    pthread_join(thread_id, NULL);

    return 0;
}