//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_SITES 10
#define SITE_NAME_LEN 100
#define CHECK_INTERVAL 60 // seconds

// Struct to hold site info
typedef struct {
    char name[SITE_NAME_LEN];
    CURL* curl;
} site_t;

void log_error(const char* msg) {
    fprintf(stderr, "Error: %s\n", msg);
}

size_t write_data(void* buffer, size_t size, size_t nmemb, void* userp) {
    char* data = (char*)buffer;
    size_t len = size * nmemb;
    printf("%s", data);
    return len;
}

int check_site(site_t* site) {
    CURLcode res;
    char* url = malloc(strlen(site->name) + 9); // "http://" + site name + "/"
    sprintf(url, "http://%s/", site->name);

    curl_easy_setopt(site->curl, CURLOPT_URL, url);
    curl_easy_setopt(site->curl, CURLOPT_WRITEFUNCTION, write_data);

    res = curl_easy_perform(site->curl);
    if(res!= CURLE_OK) {
        log_error(curl_easy_strerror(res));
        return 0;
    }

    return 1;
}

void check_sites(site_t sites[], int num_sites) {
    time_t last_check = time(NULL);

    while(1) {
        sleep(CHECK_INTERVAL);

        time_t current_time = time(NULL);
        if(current_time - last_check >= CHECK_INTERVAL) {
            last_check = current_time;

            for(int i = 0; i < num_sites; i++) {
                if(!check_site(&sites[i])) {
                    log_error("Site is down!");
                }
            }
        }
    }
}

int main(int argc, char** argv) {
    if(argc < 2) {
        log_error("Usage:./program <num_sites>");
        return 1;
    }

    int num_sites = atoi(argv[1]);
    if(num_sites > MAX_SITES || num_sites <= 0) {
        log_error("Invalid number of sites.");
        return 1;
    }

    site_t sites[num_sites];

    for(int i = 0; i < num_sites; i++) {
        printf("Enter site name for site %d: ", i+1);
        scanf("%s", sites[i].name);

        sites[i].curl = curl_easy_init();
        if(!sites[i].curl) {
            log_error("Failed to init curl.");
            return 1;
        }
    }

    check_sites(sites, num_sites);

    return 0;
}