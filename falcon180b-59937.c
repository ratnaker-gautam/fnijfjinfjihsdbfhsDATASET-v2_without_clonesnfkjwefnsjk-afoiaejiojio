//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

struct response_data {
    char *data;
    size_t size;
};

void write_data(void *ptr, size_t size, size_t nmemb, void *userp) {
    struct response_data *data = (struct response_data *) userp;
    size_t new_size = data->size + size * nmemb;
    char *new_data = (char *) realloc(data->data, new_size);
    if (new_data == NULL) {
        fprintf(stderr, "realloc failed\n");
        exit(1);
    }
    data->data = new_data;
    memcpy(&data->data[data->size], ptr, size * nmemb);
    data->size = new_size;
}

void print_response(struct response_data *data) {
    printf("Response:\n%s\n", data->data);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <HTTP URL>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        struct response_data response_data = {0};
        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response_data);
        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            print_response(&response_data);
        }

        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}