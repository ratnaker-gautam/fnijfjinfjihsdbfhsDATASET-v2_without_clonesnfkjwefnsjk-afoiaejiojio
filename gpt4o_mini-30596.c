//GPT-4o-mini DATASET v1.0 Category: Building a IMAP Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

struct response {
    char *data;
    size_t size;
};

static size_t write_callback(void *ptr, size_t size, size_t nmemb, struct response *resp) {
    size_t realsize = size * nmemb;
    resp->data = realloc(resp->data, resp->size + realsize + 1);
    if (resp->data == NULL) {
        fprintf(stderr, "Not enough memory (realloc returned NULL)\n");
        return 0;
    }
    memcpy(&(resp->data[resp->size]), ptr, realsize);
    resp->size += realsize;
    resp->data[resp->size] = 0;
    return realsize;
}

void imap_request(CURL *curl, const char *url, const char *username, const char *password, struct response *resp) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_USERNAME, username);
    curl_easy_setopt(curl, CURLOPT_PASSWORD, password);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, resp);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_perform(curl);
}

void cleanup_response(struct response *resp) {
    if (resp->data) {
        free(resp->data);
        resp->data = NULL;
    }
    resp->size = 0;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <username> <password> <server>\n", argv[0]);
        return EXIT_FAILURE;
    }

    CURL *curl;
    CURLcode res;
    struct response resp = { .data = NULL, .size = 0 };

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        char url[256];
        snprintf(url, sizeof(url), "imaps://%s/INBOX", argv[3]);

        printf("Connecting to %s...\n", url);
        imap_request(curl, url, argv[1], argv[2], &resp);
        
        if (resp.size > 0) {
            printf("Response: %s\n", resp.data);
        } else {
            fprintf(stderr, "Failed to retrieve any data.\n");
        }

        cleanup_response(&resp);
        curl_easy_cleanup(curl);
    } else {
        fprintf(stderr, "Failed to initialize CURL.\n");
    }

    curl_global_cleanup();
    return EXIT_SUCCESS;
}