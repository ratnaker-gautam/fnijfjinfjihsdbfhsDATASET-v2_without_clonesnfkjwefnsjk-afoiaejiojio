//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <curl/curl.h>

// Callback function for writing response data to a file
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    return fwrite(ptr, size, nmemb, stream);
}

// Function for setting custom headers
void set_headers(CURL *curl) {
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, "Content-Type: application/json");
}

// Function for making HTTP requests
int make_request(CURL *curl, const char *url, const char *method, const char *data) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, NULL);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    CURLcode res = curl_easy_perform(curl);
    if (res!= CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n",
                curl_easy_strerror(res));
        return 1;
    }
    return 0;
}

int main() {
    CURL *curl;
    CURLcode res;

    // Initialize curl
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if (curl == NULL) {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    // Set custom headers
    set_headers(curl);

    // Make a GET request
    char *url = "https://jsonplaceholder.typicode.com/posts/1";
    res = make_request(curl, url, "GET", NULL);
    if (res!= 0) {
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    // Make a POST request
    const char *data = "{\"title\": \"foo\", \"body\": \"bar\", \"userId\": 1}";
    res = make_request(curl, "https://jsonplaceholder.typicode.com/posts", "POST", data);
    if (res!= 0) {
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    // Make a PUT request
    url = "https://jsonplaceholder.typicode.com/posts/1";
    res = make_request(curl, url, "PUT", data);
    if (res!= 0) {
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    // Make a DELETE request
    res = make_request(curl, url, "DELETE", NULL);
    if (res!= 0) {
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        return 1;
    }

    // Cleanup
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return 0;
}