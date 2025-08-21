//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>
#include <pthread.h>

#define MAX_URLS 10
#define MAX_URL_LENGTH 256
#define CHECK_INTERVAL 60

struct url_info {
    char url[MAX_URL_LENGTH];
    int status;
    time_t last_checked;
};

struct url_info urls[MAX_URLS];
int num_urls = 0;

pthread_mutex_t mutex;

void *monitor_thread(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        for (int i = 0; i < num_urls; i++) {
            struct url_info *url = &urls[i];
            if (time(NULL) - url->last_checked >= CHECK_INTERVAL) {
                // Check the URL's status
                int status = check_url(url->url);
                if (status != url->status) {
                    // The URL's status has changed, so send an alert
                    send_alert(url->url, status);
                }
                url->status = status;
                url->last_checked = time(NULL);
            }
        }
        pthread_mutex_unlock(&mutex);
        sleep(CHECK_INTERVAL);
    }
    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the monitoring thread
    pthread_t thread;
    pthread_create(&thread, NULL, monitor_thread, NULL);

    // Add some URLs to the list
    add_url("https://www.example.com");
    add_url("https://www.google.com");
    add_url("https://www.facebook.com");

    // Keep the main thread running
    while (1) {
        sleep(1);
    }

    return 0;
}

int check_url(char *url) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Get the IP address of the host
    struct hostent *host = gethostbyname(url);
    if (host == NULL) {
        perror("gethostbyname");
        close(sock);
        return -1;
    }

    // Connect to the host
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    memcpy(&addr.sin_addr.s_addr, host->h_addr_list[0], host->h_length);
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(sock);
        return -1;
    }

    // Send an HTTP request
    char request[] = "HEAD / HTTP/1.1\r\nHost: "
                     "www.example.com\r\n\r\n";
    if (send(sock, request, strlen(request), 0) < 0) {
        perror("send");
        close(sock);
        return -1;
    }

    // Receive the HTTP response
    char response[1024];
    int n = recv(sock, response, sizeof(response), 0);
    if (n < 0) {
        perror("recv");
        close(sock);
        return -1;
    }

    // Parse the HTTP response
    char *status_line = strtok(response, "\r\n");
    if (status_line == NULL) {
        close(sock);
        return -1;
    }

    // Extract the status code from the status line
    char *status_code = strtok(status_line, " ");
    if (status_code == NULL) {
        close(sock);
        return -1;
    }

    // Close the socket
    close(sock);

    // Return the status code
    return atoi(status_code);
}

void send_alert(char *url, int status) {
    // Send an email alert
    // ...

    // Log the alert to a file
    // ...
}

void add_url(char *url) {
    pthread_mutex_lock(&mutex);
    if (num_urls < MAX_URLS) {
        strcpy(urls[num_urls].url, url);
        urls[num_urls].status = -1;
        urls[num_urls].last_checked = 0;
        num_urls++;
    }
    pthread_mutex_unlock(&mutex);
}