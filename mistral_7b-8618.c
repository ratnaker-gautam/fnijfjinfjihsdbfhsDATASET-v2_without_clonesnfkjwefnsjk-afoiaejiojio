//MISTRAL-7B DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <curl/curl.h>

#define SERVER "pop.gmail.com"
#define PORT 995
#define USER "user@gmail.com"
#define PASS "password"

size_t writefunc(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stdout);
    return written;
}

int main() {
    CURL *curl;
    CURLcode res;
    FILE *fp;

    curl = curl_easy_init();
    if(curl) {
        fp = popen("tail -f /tmp/mail.box", "w");

        curl_easy_setopt(curl, CURLOPT_URL, "tls://");
        curl_easy_setopt(curl, CURLOPT_URL, SERVER);
        curl_easy_setopt(curl, CURLOPT_PORT, PORT);
        curl_easy_setopt(curl, CURLOPT_USERNAME, USER);
        curl_easy_setopt(curl, CURLOPT_PASSWORD, PASS);
        curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL);
        curl_easy_setopt(curl, CURLOPT_READFUNCTION, NULL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writefunc);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                 curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
        pclose(fp);
    }

    curl_global_cleanup();

    return EXIT_SUCCESS;
}