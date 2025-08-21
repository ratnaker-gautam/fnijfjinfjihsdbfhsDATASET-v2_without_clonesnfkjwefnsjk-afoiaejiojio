//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((char*)userp)[(size*nmemb)-1] = '\0';
    return size * nmemb;
}

int main(int argc, char* argv[]) {
    CURL* curl;
    CURLcode res;
    char* url = "https://api.example.com/data";
    char* user_agent = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3";
    struct curl_slist* headers = NULL;
    char* response = NULL;

    curl = curl_easy_init();
    if (curl) {
        // Set URL
        curl_easy_setopt(curl, CURLOPT_URL, url);

        // Set HTTP method
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "GET");

        // Set user agent
        headers = curl_slist_append(headers, user_agent);
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        // Set callback function for response data
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);

        // Set pointer for response data
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        // Perform request
        res = curl_easy_perform(curl);

        // Check for errors
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }

        // Cleanup
        curl_easy_cleanup(curl);
        curl_slist_free_all(headers);
        free(response);
    }

    return 0;
}