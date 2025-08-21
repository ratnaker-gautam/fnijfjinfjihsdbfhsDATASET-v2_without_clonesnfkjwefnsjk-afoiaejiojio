//Code Llama-13B DATASET v1.0 Category: Building a HTTP Client ; Style: beginner-friendly
/*
 * A simple HTTP client example program in C.
 *
 * This program demonstrates how to make a HTTP request using the `libcurl` library
 * in a beginner-friendly style.
 */

#include <stdio.h>
#include <curl/curl.h>

int main()
{
    // Set the URL to make a request to.
    const char* url = "https://www.example.com";

    // Set the request method.
    const char* method = "GET";

    // Set the request headers.
    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, "Accept: */*");
    headers = curl_slist_append(headers, "User-Agent: My HTTP Client");

    // Set the request body.
    const char* body = "";

    // Set the request options.
    struct curl_slist* options = NULL;
    options = curl_slist_append(options, "CURLOPT_URL: url");
    options = curl_slist_append(options, "CURLOPT_HTTPHEADER: headers");
    options = curl_slist_append(options, "CURLOPT_CUSTOMREQUEST: method");
    options = curl_slist_append(options, "CURLOPT_POSTFIELDS: body");

    // Initialize the curl session.
    CURL* curl = curl_easy_init();

    // Set the curl session options.
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body);

    // Perform the request.
    CURLcode res = curl_easy_perform(curl);

    // Check for errors.
    if (res != CURLE_OK)
    {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        return 1;
    }

    // Clean up.
    curl_slist_free_all(headers);
    curl_slist_free_all(options);
    curl_easy_cleanup(curl);

    return 0;
}