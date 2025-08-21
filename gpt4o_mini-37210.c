//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#define CACHE_SIZE 10
#define URL_LENGTH 256
#define RESPONSE_LENGTH 1024

typedef struct {
    char url[URL_LENGTH];
    char response[RESPONSE_LENGTH];
} CacheEntry;

CacheEntry cache[CACHE_SIZE];
int cache_count = 0;

size_t WriteCallback(void *ptr, size_t size, size_t nmemb, char *data) {
    strncat(data, ptr, size * nmemb);
    return size * nmemb;
}

void initialize_cache() {
    for (int i = 0; i < CACHE_SIZE; i++) {
        memset(cache[i].url, 0, URL_LENGTH);
        memset(cache[i].response, 0, RESPONSE_LENGTH);
    }
}

char* get_from_cache(const char* url) {
    for (int i = 0; i < cache_count; i++) {
        if (strcmp(cache[i].url, url) == 0) {
            printf("Cache hit for URL: %s\n", url);
            return cache[i].response;
        }
    }
    return NULL;
}

void add_to_cache(const char* url, const char* response) {
    if (cache_count < CACHE_SIZE) {
        strcpy(cache[cache_count].url, url);
        strcpy(cache[cache_count].response, response);
        cache_count++;
    } else {
        // Replace the oldest entry (simple eviction policy)
        for (int i = 1; i < CACHE_SIZE; i++) {
            cache[i-1] = cache[i];
        }
        strcpy(cache[CACHE_SIZE - 1].url, url);
        strcpy(cache[CACHE_SIZE - 1].response, response);
    }
}

void fetch_url(const char *url) {
    char response[RESPONSE_LENGTH] = {0};
    char *cached_response = get_from_cache(url);
    
    if (cached_response) {
        printf("Retrieved from cache:\n%s\n", cached_response);
        return;
    }
    
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_ALL);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        } else {
            printf("Fetched content from URL: %s\n%s\n", url, response);
            add_to_cache(url, response);
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    initialize_cache();
    char url[URL_LENGTH];

    while (1) {
        printf("Enter a URL to fetch (or 'exit' to quit): ");
        fgets(url, URL_LENGTH, stdin);
        url[strcspn(url, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(url, "exit") == 0) break;

        fetch_url(url);
    }

    return 0;
}