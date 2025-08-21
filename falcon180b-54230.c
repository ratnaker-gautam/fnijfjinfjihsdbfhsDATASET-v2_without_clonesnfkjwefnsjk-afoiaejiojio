//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define BUFFER_SIZE 4096

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    char *ptr = (char*) contents;
    FILE *file = (FILE*) userp;
    if (fwrite(ptr, 1, realsize, file)!= realsize) {
        return 0;
    }
    return realsize;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    CURLcode res;
    FILE *outfile;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        outfile = fopen("output.txt", "wb");
        if (!outfile) {
            printf("Failed to open output file\n");
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, outfile);

        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            printf("Error downloading URL: %s\n", curl_easy_strerror(res));
        } else {
            printf("Downloaded URL successfully\n");
        }

        fclose(outfile);
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
    return 0;
}