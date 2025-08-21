//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_URL_LEN 1024
#define MAX_RESPONSE_LEN 10240

/* Function to perform HTTP GET request */
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    char *buffer = (char*)malloc(size * nmemb);
    if (buffer == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for response buffer.\n");
        exit(EXIT_FAILURE);
    }
    memcpy(buffer, contents, size * nmemb);
    ((char**)userp)[0] = buffer;
    return size * nmemb;
}

/* Function to check if the given URL is reachable */
int CheckURLReachability(const char *url)
{
    CURL *curl;
    CURLcode res;
    char response[MAX_RESPONSE_LEN] = {0};

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    if (strlen(response) > 0) {
        return 1;
    } else {
        return 0;
    }
}

/* Function to run in a separate thread and monitor the given URL periodically */
void *MonitorURL(void *arg)
{
    const char *url = (const char*)arg;
    int reachable = 1;

    while (reachable) {
        sleep(60); // Check every minute
        reachable = CheckURLReachability(url);

        if (!reachable) {
            fprintf(stderr, "Warning: %s is not reachable.\n", url);
        }
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t thread_id;
    int i;

    if (argc < 2) {
        fprintf(stderr, "Error: Please provide at least one URL to monitor.\n");
        exit(EXIT_FAILURE);
    }

    for (i = 1; i < argc; i++) {
        pthread_create(&thread_id, NULL, MonitorURL, (void*)argv[i]);
    }

    while (1) {
        sleep(3600); // Check every hour
    }

    return 0;
}