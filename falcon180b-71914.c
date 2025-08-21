//Falcon-180B DATASET v1.0 Category: Website Uptime Monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define SERVER_NAME "www.example.com"
#define CHECK_INTERVAL 60 // seconds
#define TIMEOUT 10 // seconds

int is_server_up(char *url) {
    CURL *curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, TIMEOUT);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, TIMEOUT);

        res = curl_easy_perform(curl);

        if (res!= CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    return res == CURLE_OK;
}

void send_email(char *subject, char *message) {
    FILE *fp;
    char buf[1024];

    fp = popen("echo \"Subject: %s\n%s\" | /usr/sbin/ssmtp user@example.com", "w");
    if (!fp) {
        perror("popen");
        exit(1);
    }

    fprintf(fp, "Subject: %s\n", subject);
    fprintf(fp, "%s", message);

    pclose(fp);
}

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    char buffer[1024];

    while (1) {
        if (is_server_up(SERVER_NAME)) {
            printf("Server is up\n");
        } else {
            send_email("Server is down", "The server at www.example.com is down");
            printf("Server is down\n");
        }

        sleep(CHECK_INTERVAL);
    }

    return 0;
}