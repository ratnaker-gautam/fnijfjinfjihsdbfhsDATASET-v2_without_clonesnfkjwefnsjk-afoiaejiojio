//MISTRAL-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <curl/curl.h>

#define WEBSITE_URL "http://example.com"
#define LOG_FILE "website_monitor.log"
#define BUFFER_SIZE 256

struct log_entry {
    time_t timestamp;
    char error[BUFFER_SIZE];
};

void write_log_entry(const char *error_message) {
    int fd = open(LOG_FILE, O_WRONLY | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Failed to open log file");
        return;
    }

    struct log_entry entry = {time(NULL), error_message};
    ssize_t written = write(fd, (char *) &entry, sizeof(entry));

    if (written != sizeof(entry)) {
        perror("Failed to write log entry");
    }

    close(fd);
}

size_t write_data(void *ptr, size_t size, size_t nmemb, struct curl_s *s) {
    return size * nmemb;
}

int main() {
    CURL *curl;
    int ret;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, WEBSITE_URL);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, malloc(BUFFER_SIZE));

        ret = curl_easy_perform(curl);

        if (ret != CURLE_OK) {
            const char *error_message = curl_easy_strerror(ret);
            write_log_entry(error_message);
            fprintf(stderr, "Error accessing website: %s\n", error_message);
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    while (1) {
        sleep(60); // Wait for 1 minute before checking again
        main();
    }

    return 0;
}