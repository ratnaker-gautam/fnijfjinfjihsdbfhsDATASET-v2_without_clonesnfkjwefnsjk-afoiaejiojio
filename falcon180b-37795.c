//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>
#include <pthread.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_URL_LEN 1024
#define MAX_THREADS 10
#define MAX_SOCKETS 10

struct url_data {
    char url[MAX_URL_LEN];
    int sockfd;
};

void *monitor_url(void *arg) {
    struct url_data *data = (struct url_data *) arg;
    char response[1024];
    int ret;

    while (1) {
        ret = curl_easy_perform(data->url);
        if (ret!= CURLE_OK) {
            printf("Error: %s\n", curl_easy_strerror(ret));
        } else {
            printf("URL %s is up\n", data->url);
        }
        sleep(60); // Check every minute
    }

    return NULL;
}

int main() {
    CURL *curl;
    FILE *fp;
    char line[1024];
    int num_urls = 0;
    struct url_data urls[MAX_URL_LEN];

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        if (fp = fopen("urls.txt", "r")) {
            while (fgets(line, sizeof(line), fp)) {
                strcpy(urls[num_urls].url, line);
                num_urls++;
            }
            fclose(fp);
        }

        pthread_t threads[MAX_THREADS];
        int i;
        for (i = 0; i < num_urls; i++) {
            pthread_create(&threads[i], NULL, monitor_url, &urls[i]);
        }

        for (i = 0; i < num_urls; i++) {
            pthread_join(threads[i], NULL);
        }
    } else {
        fprintf(stderr, "Error initializing curl\n");
        exit(1);
    }

    curl_global_cleanup();
    return 0;
}