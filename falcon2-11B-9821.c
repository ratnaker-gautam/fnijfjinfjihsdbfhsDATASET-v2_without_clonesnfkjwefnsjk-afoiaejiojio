//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: synchronous
#include <stdio.h>
#include <curl/curl.h>

CURL *curl;

int getResponse(const char *url) {
    CURLcode res;
    CURL *easy_handle;
    easy_handle = curl_easy_init();
    if (easy_handle == NULL) {
        printf("curl_easy_init failed\n");
        return -1;
    }
    curl_easy_setopt(easy_handle, CURLOPT_URL, url);
    curl_easy_setopt(easy_handle, CURLOPT_WRITEFUNCTION, NULL);
    curl_easy_setopt(easy_handle, CURLOPT_WRITEDATA, NULL);
    res = curl_easy_perform(easy_handle);
    if (res!= CURLE_OK) {
        printf("curl_easy_perform failed: %s\n",
               curl_easy_strerror(res));
        return -1;
    }
    return 0;
}

void handleErrors(CURLcode code) {
    if (code!= CURLE_OK) {
        printf("curl_easy_perform failed: %s\n",
               curl_easy_strerror(code));
    }
}

int sendRequest(const char *url, const char *body) {
    CURL *easy_handle;
    easy_handle = curl_easy_init();
    if (easy_handle == NULL) {
        printf("curl_easy_init failed\n");
        return -1;
    }
    curl_easy_setopt(easy_handle, CURLOPT_URL, url);
    curl_easy_setopt(easy_handle, CURLOPT_POSTFIELDS, body);
    curl_easy_setopt(easy_handle, CURLOPT_WRITEFUNCTION, NULL);
    curl_easy_setopt(easy_handle, CURLOPT_WRITEDATA, NULL);
    CURLcode res = curl_easy_perform(easy_handle);
    if (res!= CURLE_OK) {
        printf("curl_easy_perform failed: %s\n",
               curl_easy_strerror(res));
        return -1;
    }
    return 0;
}

void handleResponse(int code, const char *body) {
    printf("Response code: %d\n", code);
    printf("Response body: %s\n", body);
}

int main() {
    char *url = "https://httpbin.org/post";
    char *body = "{\"name\": \"John Doe\"}";
    int res = sendRequest(url, body);
    if (res == 0) {
        handleResponse(getResponse(url), body);
    }
    curl_easy_cleanup(curl);
    return 0;
}