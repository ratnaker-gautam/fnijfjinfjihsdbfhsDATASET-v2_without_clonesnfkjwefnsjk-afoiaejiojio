//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <curl/curl.h>

#define BUFFER_SIZE 1024
#define TEST_FILE_SIZE 1048576 // 1MB
#define NUM_TESTS 5

void init_curl(CURL *curl);
size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream);
double get_current_time(void);

int main() {
    int i, j;
    CURL *curl;
    FILE *fp;
    size_t recv_size;
    struct stat st;
    double download_time, total_time = 0.0;

    curl = curl_easy_init();

    if(curl) {
        for(i = 0; i < NUM_TESTS; i++) {
            fp = fopen("test_file.bin", "wb");

            init_curl(curl);

            curl_easy_setopt(curl, CURLOPT_URL, "http://example.com/test_file.bin");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

            download_time = get_current_time();
            curl_easy_perform(curl);
            total_time += get_current_time() - download_time;
            fclose(fp);
        }

        curl_easy_cleanup(curl);

        printf("Downloaded %d bytes in %d tests. Average download time: %f seconds. Average download speed: %f bytes/second\n", (int)lseek(fileno(fp), 0, SEEK_END), NUM_TESTS, total_time/NUM_TESTS, (TEST_FILE_SIZE/total_time)/NUM_TESTS);
    }

    curl_global_cleanup();

    return 0;
}

void init_curl(CURL *curl) {
    curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
}

size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

double get_current_time(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec/1000000.0;
}