//MISTRAL-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: accurate
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <curl/curl.h>

#define PROXY_PORT 8080
#define BUFFER_SIZE 4096

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    fwrite(contents, size, realsize, stdout);
    return realsize;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <target URL>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int fd_server, fd_client;
    struct sockaddr_in server_addr, client_addr;

    // Initialize libcurl
    curl_global_init(CURL_GLOBAL_DEFAULT);

    fd_server = socket(AF_INET, SOCK_STREAM, 0);
    if (fd_server < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PROXY_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(fd_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(fd_server, 1);
    printf("Listening on port %d...\n", PROXY_PORT);

    while (true) {
        int client_len = sizeof(client_addr);
        fd_client = accept(fd_server, (struct sockaddr *)&client_addr, &client_len);

        if (fd_client < 0) {
            perror("accept");
            continue;
        }

        printf("Accepted connection from %s\n", inet_ntoa(client_addr.sin_addr));

        CURL *curl;
        CURLcode res;

        curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, argv[1]);

            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, stdout);

            curl_easy_setopt(curl, CURLOPT_PROXY, "127.0.0.1:8080");
            curl_easy_setopt(curl, CURLOPT_PROXYPORT, PROXY_PORT);

            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            }

            curl_easy_cleanup(curl);
        }

        close(fd_client);
    }

    close(fd_server);
    curl_global_cleanup();

    return EXIT_SUCCESS;
}