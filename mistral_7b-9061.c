//MISTRAL-7B DATASET v1.0 Category: Building a FTP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024
#define USAGE "Usage: %s [OPTIONS] <URL> <LOCAL_FILE>\n"

static size_t writefunc(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

int main(int argc, char *argv[]) {
    int i;
    CURL *curl;
    FILE *fp;
    CURLcode res;
    struct curl_slist *headers = NULL;

    if (argc != 3) {
        fprintf(stderr, USAGE, argv[0]);
        exit(1);
    }

    curl = curl_easy_init();
    if (curl) {
        const char *url = argv[1];
        const char *local_file = argv[2];

        fp = fopen(local_file, "wb");
        if (!fp) {
            fprintf(stderr, "Failed to open local file for write.\n");
            curl_easy_cleanup(curl);
            exit(1);
        }

        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writefunc);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

        // Set optional features
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
        headers = curl_slist_append(headers, "User-Agent: MyFTPClient/1.0");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        // Perform the request, res will get the return code
        res = curl_easy_perform(curl);

        // Check for errors
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        // Always cleanup
        curl_easy_cleanup(curl);
        fclose(fp);

        // Free the header list
        curl_slist_free_all(headers);
    }

    return 0;
}