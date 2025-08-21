//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024
#define FILE_SIZE_LIMIT 10485760

size_t write_callback(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

struct timeval start_time, end_time;
double transfer_time;

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <url> <output_file>\n", argv[0]);
        return 1;
    }

    CURL *curl;
    FILE *output_file;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        output_file = fopen(argv[2], "wb");
        if(output_file == NULL) {
            fprintf(stderr, "Failed to open output file: %s\n", argv[2]);
            curl_easy_cleanup(curl);
            return 1;
        }

        curl_easy_setopt(curl, CURLOPT_URL, argv[1]);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, output_file);

        gettimeofday(&start_time, NULL);
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "Download failed: %s\n", curl_easy_strerror(res));
            fclose(output_file);
            curl_easy_cleanup(curl);
            return 1;
        }

        fclose(output_file);

        gettimeofday(&end_time, NULL);
        transfer_time = (double)(end_time.tv_sec * 1000 + end_time.tv_usec / 1000.0) -
                       (double)(start_time.tv_sec * 1000 + start_time.tv_usec / 1000.0);

        struct stat file_stat;
        if (stat(argv[2], &file_stat) != 0) {
            fprintf(stderr, "Failed to get file size: %s\n", argv[2]);
            curl_easy_cleanup(curl);
            return 1;
        }

        printf("Transfer completed. File size: %lld bytes. Transfer rate: %.2f KB/s.\n",
               (long long)file_stat.st_size, (transfer_time * 8.0 * 1024.0 / (double)1024.0));

        curl_easy_cleanup(curl);
    }

    return 0;
}