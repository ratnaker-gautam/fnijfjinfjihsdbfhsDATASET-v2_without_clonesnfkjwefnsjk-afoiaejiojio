//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_REQUESTS 1000
#define MAX_REQUEST_LEN 1024

struct request {
    char data[MAX_REQUEST_LEN];
    time_t timestamp;
};

struct request requests[MAX_REQUESTS];
int num_requests = 0;

void log_request(char* data) {
    if (num_requests >= MAX_REQUESTS) {
        printf("Error: Request log is full.\n");
        return;
    }

    strncpy(requests[num_requests].data, data, MAX_REQUEST_LEN);
    requests[num_requests].timestamp = time(NULL);
    num_requests++;
}

int is_valid_ip(char* ip) {
    int i, j;
    char* parts[4];

    if (sscanf(ip, "%d.%d.%d.%d", &i, &i, &i, &i)!= 4) {
        return 0;
    }

    for (j = 0; j < 4; j++) {
        if (i < 0 || i > 255) {
            return 0;
        }
        parts[j] = malloc(3);
        sprintf(parts[j], "%d", i);
        i += 256;
    }

    return 1;
}

int is_valid_url(char* url) {
    int i;

    for (i = 0; url[i]!= '\0'; i++) {
        if (!isalnum(url[i]) && url[i]!= '/' && url[i]!= '.' && url[i]!= '-') {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_REQUEST_LEN];

    while (1) {
        printf("Enter a request (IP:PORT URL): ");
        fgets(input, MAX_REQUEST_LEN, stdin);

        char* ip = strtok(input, " ");
        char* port = strtok(NULL, " ");
        char* url = strtok(NULL, " ");

        if (ip == NULL || port == NULL || url == NULL) {
            printf("Error: Invalid request format.\n");
            continue;
        }

        if (!is_valid_ip(ip)) {
            printf("Error: Invalid IP address.\n");
            continue;
        }

        if (!is_valid_url(url)) {
            printf("Error: Invalid URL.\n");
            continue;
        }

        log_request(input);
    }

    return 0;
}