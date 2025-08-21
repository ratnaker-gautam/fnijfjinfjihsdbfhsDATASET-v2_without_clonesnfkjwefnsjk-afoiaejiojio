//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

int main(int argc, char *argv[])
{

    CURL *curl;
    CURLcode res;
    char *url;

    if (argc == 2)
    {
        // if user provided a url
        url = argv[1];
    }
    else
    {
        // default url
        url = "https://www.example.com";
    }

    // initialize curl
    curl = curl_easy_init();
    if (!curl)
    {
        fprintf(stderr, "curl_easy_init() failed\n");
        return 1;
    }

    /*The request will be sent to the specified URL. This parameter must be a char
    * pointer and may be a zero-length string if GET is used. GET is the
    * default method. If you POST or PUT data, you must set the POSTFIELDS or
    * PUTFIELDS options respectively.*/
    curl_easy_setopt(curl, CURLOPT_URL, url);

    /*If the CURLOPT_FOLLOWLOCATION is enabled (non-zero), the library will follow any
     * Location: header that the server sends in the response. This is considered a
     * best practice and is enabled by default.*/
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    /* Set the response data to be written to a memory area. This is a pointer to
    * memory, and the size of the memory area must be specified with
    * CURLOPT_BUFFERSIZE. By default, it's 0. When this option is specified, data
    * is written to the memory area and CURLOPT_WRITEFUNCTION is ignored. */
    char *buffer = malloc(1024);
    if (!buffer)
    {
        fprintf(stderr, "failed to allocate memory for buffer\n");
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_WRITEDATA, buffer);
    curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 1024L);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK)
    {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        free(buffer);
        curl_easy_cleanup(curl);
        return 1;
    }

    // print the response data
    printf("Response:\n%s\n", buffer);

    free(buffer);
    curl_easy_cleanup(curl);

    return 0;
}