//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_URL_LEN 512
#define MAX_THREAD 10
#define SLEEP_SEC 60

typedef struct {
    char url[MAX_URL_LEN];
    int status;
} URL_STATUS;

void* check_url(void* arg) {
    URL_STATUS* url_status = (URL_STATUS*) arg;
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url_status->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, NULL);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, NULL);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK) {
            url_status->status = res;
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    return NULL;
}

int main() {
    FILE* fp;
    char line[MAX_URL_LEN];
    URL_STATUS url_status[MAX_THREAD];
    pthread_t tid[MAX_THREAD];
    int i, num_threads = 0;

    fp = fopen("urls.txt", "r");
    if(!fp) {
        printf("Error: Cannot open file.\n");
        return 1;
    }

    while(fgets(line, MAX_URL_LEN, fp)) {
        if(num_threads >= MAX_THREAD) {
            printf("Error: Maximum number of threads reached.\n");
            fclose(fp);
            return 1;
        }
        strcpy(url_status[num_threads].url, line);
        pthread_create(&tid[num_threads], NULL, check_url, &url_status[num_threads]);
        num_threads++;
    }

    fclose(fp);

    for(i=0; i<num_threads; i++) {
        pthread_join(tid[i], NULL);
    }

    return 0;
}