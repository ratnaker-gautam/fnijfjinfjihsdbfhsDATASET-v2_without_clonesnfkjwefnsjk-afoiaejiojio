//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

// Mutex for critical section
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for waiting
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Flag to indicate if the program should continue running
int continue_running = 1;

// Function to check if a website is up
size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *data = (char*)ptr;
    size_t realsize = size * nmemb;
    FILE *file = (FILE*)userp;
    return fwrite(data, realsize, 1, file);
}

int check_website(char* url) {
    CURL *curl;
    FILE *fp;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        fp = fopen("response.txt", "wb");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        else
            printf("Website is up\n");
        fclose(fp);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    return 0;
}

void* monitor_website(void* arg) {
    char* url = (char*)arg;

    while(continue_running) {
        check_website(url);
        sleep(5);
    }

    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thread_id;

    if(argc!= 2) {
        printf("Usage: %s <website_url>\n", argv[0]);
        return 0;
    }

    char* url = argv[1];

    pthread_create(&thread_id, NULL, monitor_website, (void*)url);

    while(continue_running) {
        sleep(1);
    }

    pthread_join(thread_id, NULL);

    return 0;
}