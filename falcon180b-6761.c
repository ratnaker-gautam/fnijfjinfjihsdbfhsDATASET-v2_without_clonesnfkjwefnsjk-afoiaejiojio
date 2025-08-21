//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LEN 30
#define MAX_VALUE_LEN 10

struct light {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
};

int num_lights = 0;
struct light lights[MAX_LIGHTS];

size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct light *light = (struct light*)userp;
    strncat(light->value, (char*)contents, realsize);
    return realsize;
}

int main() {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if(curl) {
        char url[100];
        for(int i=0; i<num_lights; i++) {
            sprintf(url, "http://localhost:8080/lights/%s", lights[i].name);
            curl_easy_setopt(curl, CURLOPT_URL, url);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &lights[i]);
            res = curl_easy_perform(curl);
            if(res!= CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n",
                        curl_easy_strerror(res));
            }
        }
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}