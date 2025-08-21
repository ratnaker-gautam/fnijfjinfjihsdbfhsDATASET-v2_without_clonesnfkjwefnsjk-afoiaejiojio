//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *ip;
    char *user_agent;
} Request;

typedef struct {
    int count;
    Request *requests;
} Log;

int parse_request(const char *line, Request *request) {
    char *token;
    int i = 0;

    token = strtok(line, " ");
    while (token!= NULL) {
        if (i == 0) {
            request->ip = strdup(token);
        } else if (i == 9) {
            request->user_agent = strdup(token);
        }
        i++;
        token = strtok(NULL, " ");
    }

    return i;
}

void print_request(const Request *request) {
    printf("IP: %s\n", request->ip);
    printf("User Agent: %s\n", request->user_agent);
}

void free_request(Request *request) {
    free(request->ip);
    free(request->user_agent);
}

void add_request(Log *log, const char *line) {
    Request request;
    int i = parse_request(line, &request);

    if (i == 10) {
        log->requests = realloc(log->requests, sizeof(Request) * (log->count + 1));
        log->requests[log->count] = request;
        log->count++;
    }
}

void print_log(const Log *log) {
    printf("Total requests: %d\n", log->count);
    for (int i = 0; i < log->count; i++) {
        print_request(&log->requests[i]);
    }
}

void free_log(Log *log) {
    for (int i = 0; i < log->count; i++) {
        free_request(&log->requests[i]);
    }
    free(log->requests);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Log log = {0};

    file = fopen("access.log", "r");
    if (file == NULL) {
        printf("Error: Could not open access.log\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        add_request(&log, line);
    }

    fclose(file);
    print_log(&log);
    free_log(&log);

    return 0;
}