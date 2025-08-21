//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024
#define FILE_SIZE 1048576

static size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

int main() {
    CURL *curl;
    CURLcode res;
    FILE *file;
    struct stat st;
    double start_time, elapsed_time, total_time, transfer_time;

    curl = curl_easy_init();

    if(curl) {
        file = fopen("test_file.bin", "wb");

        if(file) {
            curl_easy_setopt(curl, CURLOPT_URL, "https://example.com/1MB.bin");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);

            start_time = time(NULL);
            res = curl_easy_perform(curl);

            if(res == CURLE_OK) {
                fseek(file, 0, SEEK_END);
                stat("test_file.bin", &st);
                transfer_time = time(NULL) - start_time;

                elapsed_time = time(NULL) - start_time;
                total_time = elapsed_time / FILE_SIZE * 1024 * 1024;

                printf("Transfer rate: %.2f MB/s\n", total_time);
                printf("Download size: %ld bytes\n", st.st_size);
                printf("Transfer time: %.2f seconds\n", transfer_time);
                printf("Elapsed time: %.2f seconds\n", elapsed_time);
            }

            fclose(file);
            curl_easy_cleanup(curl);
        } else {
            fprintf(stderr, "Failed to open file for writing.\n");
            curl_easy_cleanup(curl);
        }
    } else {
        fprintf(stderr, "Failed to initialize libcurl.\n");
    }

    return 0;
}