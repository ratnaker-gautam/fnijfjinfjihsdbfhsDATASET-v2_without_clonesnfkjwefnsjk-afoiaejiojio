//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_REQUESTS 10
#define URL_LENGTH 512

typedef struct {
    char url[URL_LENGTH];
    time_t timestamp;
} HttpRequest;

void log_http_request(HttpRequest* requests, int* count, const char* url) {
    if (*count < MAX_REQUESTS) {
        strcpy(requests[*count].url, url);
        requests[*count].timestamp = time(NULL);
        (*count)++;
    } else {
        printf("Max request limit reached. Cannot log new request.\n");
    }
}

void print_request_log(HttpRequest* requests, int count) {
    printf("HTTP Request Log:\n");
    for (int i = 0; i < count; i++) {
        char time_buffer[26];
        struct tm* tm_info;
        tm_info = localtime(&requests[i].timestamp);
        strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s\n", time_buffer, requests[i].url);
    }
}

int main() {
    HttpRequest requests[MAX_REQUESTS];
    int request_count = 0;

    char input[URL_LENGTH];

    printf("Simulated HTTP Request Logger\n");
    printf("Type 'exit' to stop\n");

    while (1) {
        printf("Enter URL to log: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        if (strcmp(input, "exit") == 0) {
            break;
        }

        log_http_request(requests, &request_count, input);
        printf("Logged: %s\n", input);
        print_request_log(requests, request_count);
    }

    printf("Exiting HTTP Request Logger.\n");
    return 0;
}