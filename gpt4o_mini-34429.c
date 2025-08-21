//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <curl/curl.h>

#define MAX_FOLDERS 100
#define MAX_FOLDER_NAME_LENGTH 256

typedef struct {
    int index;
    char folder_name[MAX_FOLDER_NAME_LENGTH];
} Folder;

// Global variables
Folder folders[MAX_FOLDERS];
int folder_count = 0;
pthread_mutex_t lock;

// Callback function for curl to write data
size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    strncat((char *)userdata, ptr, size * nmemb);
    return size * nmemb;
}

// Function to list folders
void *list_folders(void *arg) {
    CURL *curl;
    CURLcode res;
    char folder_data[1024] = {0};

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, "imaps://username:password@mail.example.com/");
        curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, folder_data);

        res = curl_easy_perform(curl);
        
        if (res == CURLE_OK) {
            // Parse folder_data into folders
            char *token = strtok(folder_data, "\n");
            pthread_mutex_lock(&lock);
            while (token != NULL && folder_count < MAX_FOLDERS) {
                strncpy(folders[folder_count].folder_name, token, MAX_FOLDER_NAME_LENGTH - 1);
                folders[folder_count].folder_name[MAX_FOLDER_NAME_LENGTH - 1] = '\0'; // Null-terminate
                folders[folder_count].index = folder_count;
                folder_count++;
                token = strtok(NULL, "\n");
            }
            pthread_mutex_unlock(&lock);
        } else {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return NULL;
}

// Function to print folders
void *print_folders(void *arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < folder_count; i++) {
            printf("Folder %d: %s\n", folders[i].index + 1, folders[i].folder_name);
        }
        pthread_mutex_unlock(&lock);
        sleep(2);
    }
    return NULL;
}

int main(void) {
    pthread_t folder_thread, print_thread;

    pthread_mutex_init(&lock, NULL);

    // Start threads for listing folders and printing them
    pthread_create(&folder_thread, NULL, list_folders, NULL);
    pthread_create(&print_thread, NULL, print_folders, NULL);

    // Wait for the folder thread to complete
    pthread_join(folder_thread, NULL);

    // Use a break condition in practice to stop the print thread gracefully
    pthread_cancel(print_thread);
    pthread_join(print_thread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}