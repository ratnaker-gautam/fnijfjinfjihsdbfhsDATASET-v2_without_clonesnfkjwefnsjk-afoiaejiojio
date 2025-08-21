//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
#include <time.h>

#define MAX_SERVERS 10
#define TIMEOUT 5
#define RECHECK_INTERVAL 10
#define LOG_FILE "uptime_log.txt"

typedef struct {
    char url[256];
    int status;
    time_t last_checked;
} Server;

Server servers[MAX_SERVERS];
int server_count = 0;

void log_status(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file) {
        fprintf(log_file, "%s\n", message);
        fclose(log_file);
    } else {
        fprintf(stderr, "Error opening log file.\n");
    }
}

void check_server(Server *server) {
    CURL *curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, server->url);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L); // We only need the response code
        CURLcode res = curl_easy_perform(curl);
        
        if (res == CURLE_OK) {
            long http_code;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            server->status = (http_code >= 200 && http_code < 400) ? 1 : 0;
        } else {
            server->status = 0;
        }

        server->last_checked = time(NULL);
        curl_easy_cleanup(curl);
    }
}

void display_status(Server *server) {
    const char *status_text = server->status ? "UP" : "DOWN";
    char log_message[512];
    snprintf(log_message, sizeof(log_message), "[%s] Server %s is %s", 
             ctime(&server->last_checked), server->url, status_text);
    printf("%s", log_message);
    log_status(log_message);
}

void monitor_servers() {
    while (1) {
        for (int i = 0; i < server_count; i++) {
            check_server(&servers[i]);
            display_status(&servers[i]);
        }
        sleep(RECHECK_INTERVAL);
    }
}

void add_server(const char *url) {
    if (server_count < MAX_SERVERS) {
        strncpy(servers[server_count].url, url, sizeof(servers[server_count].url));
        servers[server_count].status = -1; // Unknown status initially
        servers[server_count].last_checked = time(NULL);
        server_count++;
    } else {
        fprintf(stderr, "Maximum server limit reached!\n");
    }
}

void load_config(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        char line[256];
        while (fgets(line, sizeof(line), file)) {
            line[strcspn(line, "\n")] = '\0'; // Remove newline char
            add_server(line);
        }
        fclose(file);
    } else {
        fprintf(stderr, "Error opening config file: %s\n", filename);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <config_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_config(argv[1]);
    if (server_count == 0) {
        fprintf(stderr, "No servers to monitor!\n");
        return EXIT_FAILURE;
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
    monitor_servers();
    curl_global_cleanup();

    return EXIT_SUCCESS;
}