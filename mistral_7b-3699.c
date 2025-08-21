//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <curl/curl.h>

struct string {
    char *ptr;
    size_t len;
};

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, struct string *s) {
    size_t new_len = s->len + size * nmemb;
    s->len = new_len + 1;
    s->ptr = (char *)realloc(s->ptr, s->len);

    memcpy(s->ptr + s->len - size * nmemb, contents, size * nmemb);

    return size * nmemb;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <URL> <OUTPUT_FILE>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;

    struct string s;
    s.len = 0;
    s.ptr = NULL;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &s);

        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);

        if (s.ptr) {
            FILE *output = fopen(argv[2], "wb");
            if (output) {
                fwrite(s.ptr, s.len, 1, output);
                fclose(output);

                free(s.ptr);
            }
        }
    }

    return 0;
}