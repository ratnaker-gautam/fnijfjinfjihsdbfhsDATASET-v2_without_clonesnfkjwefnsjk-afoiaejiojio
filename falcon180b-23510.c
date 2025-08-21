//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*)contents;
    FILE* file = (FILE*)userp;

    fwrite(data, realsize, 1, file);

    return realsize;
}

int main(int argc, char** argv)
{
    CURL* curl;
    FILE* file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    curl = curl_easy_init();

    if (curl) {
        file = fopen("response.txt", "wb");

        if (file) {
            curl_easy_setopt(curl, CURLOPT_URL, "http://www.example.com");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

            res = curl_easy_perform(curl);

            if (res!= CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n",
                        curl_easy_strerror(res));
            }

            fclose(file);
            curl_easy_cleanup(curl);
        }
    }

    curl_global_cleanup();

    return 0;
}