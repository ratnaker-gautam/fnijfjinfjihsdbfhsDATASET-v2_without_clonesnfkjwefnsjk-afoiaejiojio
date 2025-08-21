//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1024

static pthread_t threads[MAX_THREADS];
static int num_threads = 0;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userp) {
    char *buffer = (char *)ptr;
    FILE *fp = (FILE *)userp;
    size_t written = fwrite(buffer, size, nmemb, fp);
    return written;
}

void *download_thread(void *arg) {
    const char *url = (const char *)arg;
    CURL *curl;
    FILE *fp;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        fp = fopen("output.txt", "ab");
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        res = curl_easy_perform(curl);
        if(res!= CURLE_OK)
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        else
            fprintf(stdout, "Thread %d completed\n", num_threads);
        fclose(fp);
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return NULL;
}

int main() {
    char *urls[] = {
        "https://speedtest.net/speedtest.php",
        "https://www.speedtest.net/speedtest.php",
        "https://www.google.com",
        "https://www.yahoo.com",
        "https://www.bing.com",
        "https://www.amazon.com",
        "https://www.youtube.com",
        "https://www.facebook.com",
        "https://www.twitter.com",
        "https://www.linkedin.com"
    };
    int i;

    for(i = 0; i < MAX_THREADS && i < sizeof(urls)/sizeof(urls[0]); i++) {
        pthread_create(&threads[i], NULL, download_thread, (void *)urls[i]);
        num_threads++;
    }

    for(i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}