//Falcon-180B DATASET v1.0 Category: Building a HTTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((char*)userp)[size * nmemb] = '\0';
    return size * nmemb;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s <URL> <output_file>\n", argv[0]);
        return 1;
    }

    CURL* curl;
    FILE* file;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();

    if (curl) {
        file = fopen(argv[2], "wb");
        if (!file) {
            printf("Failed to open output file.\n");
            curl_easy_cleanup(curl);
            curl_global_cleanup();
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("Error downloading URL: %s\n", curl_easy_strerror(res));
        } else {
            printf("Downloaded URL successfully.\n");
        }

        fclose(file);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    return 0;
}