//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_SIZE 1024
#define MAX_LOG_SIZE 10000

typedef struct {
    char *ip;
    char *date;
    char *method;
    char *url;
    char *user_agent;
} Request;

typedef struct {
    Request *requests;
    int num_requests;
} Log;

void log_request(Log *log, const char *ip, const char *date, const char *method, const char *url, const char *user_agent) {
    Request *request = (Request *)malloc(sizeof(Request));
    request->ip = strdup(ip);
    request->date = strdup(date);
    request->method = strdup(method);
    request->url = strdup(url);
    request->user_agent = strdup(user_agent);

    log->requests = (Request *)realloc(log->requests, sizeof(Request) * (log->num_requests + 1));
    log->requests[log->num_requests] = *request;
    log->num_requests++;
}

void print_log(Log *log) {
    for (int i = 0; i < log->num_requests; i++) {
        printf("IP: %s\n", log->requests[i].ip);
        printf("Date: %s\n", log->requests[i].date);
        printf("Method: %s\n", log->requests[i].method);
        printf("URL: %s\n", log->requests[i].url);
        printf("User Agent: %s\n\n", log->requests[i].user_agent);
    }
}

void free_log(Log *log) {
    for (int i = 0; i < log->num_requests; i++) {
        free(log->requests[i].ip);
        free(log->requests[i].date);
        free(log->requests[i].method);
        free(log->requests[i].url);
        free(log->requests[i].user_agent);
    }
    free(log->requests);
}

int main() {
    FILE *log_file;
    char line[MAX_LINE_SIZE];
    Log log = {0};

    log_file = fopen("access.log", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, log_file)!= NULL) {
        char *ip = strtok(line, " ");
        char *date_time = strtok(NULL, " ");
        char *method_url = strtok(NULL, " ");
        char *user_agent = strtok(NULL, "\r\n");

        if (ip == NULL || date_time == NULL || method_url == NULL || user_agent == NULL) {
            continue;
        }

        log_request(&log, ip, date_time, method_url, "", user_agent);

        if (log.num_requests >= MAX_LOG_SIZE) {
            break;
        }
    }

    fclose(log_file);

    print_log(&log);

    free_log(&log);

    return 0;
}