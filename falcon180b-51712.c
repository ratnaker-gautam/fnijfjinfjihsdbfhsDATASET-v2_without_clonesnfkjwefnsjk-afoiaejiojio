//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define MAX_URL_SIZE 2048
#define CHECK_INTERVAL 60 // in seconds

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    size_t realsize = size * nmemb;
    char* data = (char*) malloc(realsize + 1);
    if (data) {
        memcpy(data, contents, realsize);
        data[realsize] = '\0';
        *(char**) userp = data;
    }
    return realsize;
}

int main()
{
    CURL* curl;
    CURLcode res;
    char url[MAX_URL_SIZE];
    struct curl_slist* headers = NULL;
    char* response = NULL;
    FILE* fp = NULL;
    char* log_file = "uptime_log.txt";
    time_t last_check_time = 0;
    time_t current_time;
    int check_interval_seconds = CHECK_INTERVAL;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3");
        curl_easy_setopt(curl, CURLOPT_URL, "https://www.example.com");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        res = curl_easy_perform(curl);
        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        }
        curl_easy_cleanup(curl);
    }

    if (response) {
        fp = fopen(log_file, "a");
        if (fp) {
            current_time = time(NULL);
            if (last_check_time == 0 || current_time - last_check_time >= check_interval_seconds) {
                fprintf(fp, "%s - Site is up\n", ctime(&current_time));
                last_check_time = current_time;
            }
            fclose(fp);
        }
        free(response);
    }

    curl_global_cleanup();
    return 0;
}