//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#define MAX_SERVERS 10
#define MAX_URL_LENGTH 256
#define TIMEOUT_INTERVAL 5 // Time interval in seconds

// Structure to hold server info
typedef struct {
    char url[MAX_URL_LENGTH];
    int status; // 1 for UP, 0 for DOWN
    time_t last_checked;
} Server;

void log_event(const char *message) {
    FILE *log_file = fopen("uptime_monitor.log", "a");
    if (log_file != NULL) {
        time_t now;
        time(&now);
        fprintf(log_file, "[%s] %s\n", ctime(&now), message);
        fclose(log_file);
    }
}

size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    return size * nmemb;
}

int check_server_status(Server *server) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, server->url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT_INTERVAL);
        
        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            server->status = 0; // Server down
            char log_message[512];
            snprintf(log_message, sizeof(log_message), "ALERT: Server %s is DOWN! Error: %s", server->url, curl_easy_strerror(res));
            log_event(log_message);
        } else {
            server->status = 1; // Server up
            log_event("Server is UP: ");
        }

        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
    server->last_checked = time(NULL);
    return server->status;
}

void monitor_servers(Server servers[], int n) {
    while (1) {
        for (int i = 0; i < n; i++) {
            if (check_server_status(&servers[i])) {
                printf("Status OK: %s is UP\n", servers[i].url);
            } else {
                printf("Warning! %s is DOWN\n", servers[i].url);
            }
        }
        sleep(TIMEOUT_INTERVAL);
    }
}

int main() {
    Server servers[MAX_SERVERS] = {
        {"http://example.com", 1, 0},
        {"http://nonexistentwebsite.xyz", 1, 0},
        {"http://example.org", 1, 0},
        {"http://google.com", 1, 0},
        {"https://example.net", 1, 0},
        {"http://localhost:8000", 1, 0},
        {"http://thisurldoesnotexist.com", 1, 0},
        {"http://anotherexample.com", 1, 0},
        {"http://example.edu", 1, 0},
        {"http://survivorwebsite.com", 1, 0}
    };

    printf("Post-Apocalyptic Uptime Monitor Booting...\n");
    monitor_servers(servers, MAX_SERVERS);

    return 0;
}