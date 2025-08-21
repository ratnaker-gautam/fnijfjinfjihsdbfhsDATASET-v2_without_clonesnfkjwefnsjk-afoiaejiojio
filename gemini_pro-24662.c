//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
#include <fcntl.h>

#define MAX_URLS 100
#define MAX_URL_LEN 256
#define MAX_CHECK_INTERVAL 3600

typedef struct url_info {
    char url[MAX_URL_LEN];
    int check_interval;
    int last_checked;
    int status_code;
} url_info;

url_info urls[MAX_URLS];
int num_urls;

int sockfd;
struct sockaddr_in serv_addr;

void sigint_handler(int signum) {
    close(sockfd);
    exit(0);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    // Read the list of URLs from the file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    char line[MAX_URL_LEN];
    while (fgets(line, MAX_URL_LEN, fp) != NULL) {
        if (strlen(line) == 0 || line[0] == '#') {
            continue;
        }

        char *url = strtok(line, " ");
        char *check_interval = strtok(NULL, " ");

        if (url == NULL || check_interval == NULL) {
            fprintf(stderr, "Invalid line in file: %s", line);
            continue;
        }

        int interval = atoi(check_interval);
        if (interval < 1 || interval > MAX_CHECK_INTERVAL) {
            fprintf(stderr, "Invalid check interval: %s", check_interval);
            continue;
        }

        if (num_urls >= MAX_URLS) {
            fprintf(stderr, "Too many URLs");
            break;
        }

        strcpy(urls[num_urls].url, url);
        urls[num_urls].check_interval = interval;
        urls[num_urls].last_checked = 0;
        urls[num_urls].status_code = 0;

        num_urls++;
    }

    fclose(fp);

    // Setup the socket connection
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);

    // Catch SIGINT and clean up before exiting
    signal(SIGINT, sigint_handler);

    // Main loop
    while (1) {
        // Check if any URLs need to be checked
        for (int i = 0; i < num_urls; i++) {
            if (time(NULL) - urls[i].last_checked >= urls[i].check_interval) {
                // Check the URL and update the status code
                struct hostent *host = gethostbyname(urls[i].url);
                if (host == NULL) {
                    fprintf(stderr, "gethostbyname failed for %s", urls[i].url);
                    return 1;
                }

                serv_addr.sin_addr = *(struct in_addr *) host->h_addr;

                if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
                    perror("connect");
                    return 1;
                }

                char request[] = "GET / HTTP/1.1\r\nHost: ";
                strcat(request, urls[i].url);
                strcat(request, "\r\n\r\n");

                int sent = send(sockfd, request, strlen(request), 0);
                if (sent == -1) {
                    perror("send");
                    return 1;
                }

                char response[256];
                int received = recv(sockfd, response, 256, 0);
                if (received == -1) {
                    perror("recv");
                    return 1;
                }

                char *status_code = strstr(response, "HTTP/1.1 ");
                if (status_code == NULL) {
                    fprintf(stderr, "Invalid HTTP response from %s", urls[i].url);
                    return 1;
                }

                status_code += 9;
                urls[i].status_code = atoi(status_code);

                close(sockfd);
            }
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}