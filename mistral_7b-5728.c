//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <curl/curl.h>

#define MAX_RESPONSE_SIZE 4096
#define MAX_URL_LENGTH 1024

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    if (fwrite(contents, size, realsize, stdout) < realsize) {
        fputs("Write error\n", stderr);
        (void)fprintf(stderr, "Failed writing %ld bytes: %s\n", (long)realsize, strerror(errno));
        exit(EXIT_FAILURE);
    }

    return realsize;
}

int main(int argc, char **argv) {
    CURL *curl;
    CURLcode res;
    struct curl_slist *headers = NULL;
    const char *url;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    url = argv[1];

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

        /* Set up persistent connections */
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15);
        curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 5);

        /* Add custom request headers */
        headers = curl_slist_append(headers, "User-Agent: Paranoid HTTP Client");
        headers = curl_slist_append(headers, "Accept: */*");
        headers = curl_slist_append(headers, "Connection: close");

        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_slist_free_all(headers);

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return EXIT_SUCCESS;
}