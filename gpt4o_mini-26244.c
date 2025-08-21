//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_URLS 100
#define BUFFER_SIZE 2048
#define INTERVAL 10 // Seconds

typedef struct {
    char url[BUFFER_SIZE];
    int status; // 0: down, 1: up
} Website;

Website websites[MAX_URLS];
int website_count = 0;

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb; // We don't need the response, just executing request.
}

void check_website(const char* url) {
    CURL *curl;
    CURLcode res;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only want headers
        res = curl_easy_perform(curl);
        
        if(res == CURLE_OK) {
            long response_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
            printf("URL: %s | Response Code: %ld\n", url, response_code);
            websites[website_count - 1].status = (response_code >= 200 && response_code < 400) ? 1 : 0;
        } else {
            printf("Error accessing URL: %s | CURL error: %s\n", url, curl_easy_strerror(res));
            websites[website_count - 1].status = 0;
        }
        curl_easy_cleanup(curl);
    }
}

void load_websites(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(websites[website_count].url, BUFFER_SIZE, file) && website_count < MAX_URLS) {
        strtok(websites[website_count].url, "\n"); // Remove newline
        website_count++;
    }

    fclose(file);
}

void print_status() {
    printf("\nCurrent Website Status:\n");
    for(int i = 0; i < website_count; i++) {
        printf("%s: %s\n", websites[i].url, websites[i].status ? "UP" : "DOWN");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <website_list.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_websites(argv[1]);
    printf("Monitoring the following websites:\n");
    for (int i = 0; i < website_count; i++) {
        printf("%s\n", websites[i].url);
    }

    while (1) {
        for (int i = 0; i < website_count; i++) {
            check_website(websites[i].url);
        }
        print_status();
        printf("\nWaiting for the next check...\n");
        sleep(INTERVAL);
    }

    return EXIT_SUCCESS;
}