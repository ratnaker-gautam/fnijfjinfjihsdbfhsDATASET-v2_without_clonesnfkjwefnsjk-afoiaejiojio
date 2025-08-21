//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_URL_LEN 512
#define MAX_RESPONSE_LEN 4096
#define CHECK_INTERVAL_SEC 60

typedef struct {
    char *url;
    char *response;
    time_t last_check;
} website_t;

static size_t write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    website_t *website = (website_t *)userp;
    size_t realsize = size * nmemb;
    char *data = malloc(realsize + 1);
    memcpy(data, ptr, realsize);
    data[realsize] = '\0';

    if (website->response!= NULL) {
        free(website->response);
    }

    website->response = data;
    website->last_check = time(NULL);

    return realsize;
}

static int check_website(website_t *website) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl == NULL) {
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, website->url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, website);

    res = curl_easy_perform(curl);

    if (res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
        return 1;
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}

static void print_status(website_t *website) {
    time_t now = time(NULL);
    time_t uptime = now - website->last_check;

    if (website->response == NULL) {
        printf("Website is down\n");
    } else {
        printf("Website is up (%.2f seconds)\n", (double)uptime / (double)CHECK_INTERVAL_SEC);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    website_t website;
    website.url = argv[1];
    website.response = NULL;
    website.last_check = 0;

    while (1) {
        check_website(&website);
        print_status(&website);
        sleep(CHECK_INTERVAL_SEC);
    }

    return 0;
}