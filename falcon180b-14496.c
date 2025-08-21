//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <pthread.h>

struct speedtest {
    char *url;
    long speed;
    char *hostname;
};

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    struct speedtest *speedtest = (struct speedtest*)userp;
    size_t realsize = size * nmemb;
    speedtest->speed += realsize;
    return realsize;
}

void *speed_test(void *ptr) {
    struct speedtest *speedtest = (struct speedtest*)ptr;

    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, speedtest->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, speedtest);

        res = curl_easy_perform(curl);

        if(res!= CURLE_OK) {
            printf("curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            printf("speedtest for %s completed. speed: %ld bytes/sec\n",
                    speedtest->hostname, speedtest->speed);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return NULL;
}

int main() {
    struct speedtest speedtests[] = {
        {"https://speedtest.net/speedtest.php", "speedtest.net", NULL},
        {"https://fast.com/", "fast.com", NULL},
        {"https://www.speedtest.net/", "www.speedtest.net", NULL},
        {NULL, NULL, NULL}
    };

    pthread_t threads[3];

    int i;

    for(i = 0; speedtests[i].url!= NULL; i++) {
        speedtests[i].hostname = strdup(speedtests[i].url);
        speedtests[i].hostname = strtok(speedtests[i].hostname, "/");

        pthread_create(&threads[i], NULL, speed_test, &speedtests[i]);
    }

    for(i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}