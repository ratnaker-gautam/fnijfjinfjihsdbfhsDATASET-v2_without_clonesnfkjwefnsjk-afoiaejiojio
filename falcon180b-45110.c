//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

// Callback function to handle response data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*)malloc(realsize + 1);
    if (data!= NULL) {
        memcpy(data, contents, realsize);
        data[realsize] = '\0';
        printf("%s", data);
        free(data);
    }
    return realsize;
}

// Function to make HTTP request
int MakeRequest(const char* url, const char* method, const char* headers, const char* post_data)
{
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl == NULL) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    if (method == NULL || strcmp(method, "GET") == 0) {
        res = curl_easy_setopt(curl, CURLOPT_URL, url);
    } else if (strcmp(method, "POST") == 0) {
        res = curl_easy_setopt(curl, CURLOPT_URL, url);
        res = curl_easy_setopt(curl, CURLOPT_POST, 1);
        res = curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_data);
    } else {
        fprintf(stderr, "Invalid method specified\n");
        return 1;
    }

    if (headers!= NULL) {
        res = curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    }

    res = curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

    res = curl_easy_perform(curl);

    if (res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        return 1;
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 0;
}

int main()
{
    const char* url = "https://jsonplaceholder.typicode.com/posts/1";
    const char* method = "GET";
    const char* headers = NULL;
    const char* post_data = NULL;

    int res = MakeRequest(url, method, headers, post_data);
    if (res!= 0) {
        return res;
    }

    return 0;
}