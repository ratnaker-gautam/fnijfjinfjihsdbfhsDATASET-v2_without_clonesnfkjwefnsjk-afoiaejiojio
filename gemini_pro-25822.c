//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the maximum number of URLs to monitor
#define MAX_URLS 100

// Define the maximum length of a URL
#define MAX_URL_LENGTH 256

// Define the timeout value for each request
#define TIMEOUT_VALUE 5

// Define the interval between each request
#define INTERVAL_VALUE 60

// Define the number of times to retry a failed request
#define RETRY_COUNT 3

// Define the user agent to use for requests
#define USER_AGENT "My Website Uptime Monitor"

// Define the list of URLs to monitor
char *urls[] = {
    "https://www.google.com/",
    "https://www.facebook.com/",
    "https://www.amazon.com/",
    "https://www.youtube.com/",
    "https://www.yahoo.com/"
};

// Define the list of status codes to consider as successful
int success_codes[] = {
    200,
    201,
    202,
    203,
    204,
    205,
    206,
    207,
    208,
    226
};

// Define the list of status codes to consider as failures
int failure_codes[] = {
    400,
    401,
    403,
    404,
    405,
    406,
    407,
    408,
    409,
    410,
    411,
    412,
    413,
    414,
    415,
    416,
    417,
    418,
    421,
    422,
    423,
    424,
    425,
    426,
    427,
    428,
    429,
    431,
    451,
    500,
    501,
    502,
    503,
    504,
    505,
    506,
    507,
    508,
    509,
    510,
    511
};

// Function to check if a given status code is a success code
int is_success_code(int status_code) {
    for (int i = 0; i < sizeof(success_codes) / sizeof(int); i++) {
        if (status_code == success_codes[i]) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a given status code is a failure code
int is_failure_code(int status_code) {
    for (int i = 0; i < sizeof(failure_codes) / sizeof(int); i++) {
        if (status_code == failure_codes[i]) {
            return 1;
        }
    }

    return 0;
}

// Function to send a HTTP GET request to a given URL
int send_http_get_request(char *url) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    // Parse the URL
    struct sockaddr_in servaddr;
    char *host = strtok(url, "/");
    char *path = strtok(NULL, "");
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    servaddr.sin_addr.s_addr = inet_addr(host);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return -1;
    }

    // Send the HTTP GET request
    char request[1024];
    snprintf(request, sizeof(request), "GET %s HTTP/1.1\r\nHost: %s\r\nUser-Agent: %s\r\nConnection: close\r\n\r\n", path, host, USER_AGENT);
    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        return -1;
    }

    // Receive the HTTP response
    char response[1024];
    int bytes_received = recv(sockfd, response, sizeof(response), 0);
    if (bytes_received == -1) {
        perror("recv");
        return -1;
    }

    // Close the socket
    close(sockfd);

    // Parse the HTTP response
    char *status_line = strtok(response, "\r\n");
    char *status_code_str = strtok(NULL, " ");
    int status_code = atoi(status_code_str);

    // Return the status code
    return status_code;
}

// Function to monitor a given URL
int monitor_url(char *url) {
    // Send a HTTP GET request to the URL
    int status_code = send_http_get_request(url);
    if (status_code == -1) {
        return -1;
    }

    // Check if the status code is a success code
    if (is_success_code(status_code)) {
        return 1;
    }

    // Check if the status code is a failure code
    if (is_failure_code(status_code)) {
        return 0;
    }

    // The status code is not a success or failure code, so return an error
    return -1;
}

// Function to monitor all URLs in the list of URLs
int monitor_all_urls() {
    // Loop through the list of URLs
    for (int i = 0; i < sizeof(urls) / sizeof(char *); i++) {
        // Monitor the URL
        int status = monitor_url(urls[i]);
        if (status == -1) {
            return -1;
        }

        // Print the status of the URL
        printf("%s: %s\n", urls[i], status ? "Up" : "Down");
    }

    // Return 0 if all URLs are up, otherwise return -1
    return 0;
}

// Main function
int main() {
    // Loop forever
    while (1) {
        // Monitor all URLs
        int status = monitor_all_urls();
        if (status == -1) {
            perror("monitor_all_urls");
            return -1;
        }

        // Sleep for the interval between each request
        sleep(INTERVAL_VALUE);
    }

    // Return 0
    return 0;
}