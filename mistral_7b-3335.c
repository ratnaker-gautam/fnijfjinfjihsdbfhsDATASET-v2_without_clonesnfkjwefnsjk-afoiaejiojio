//MISTRAL-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: portable
#include <arpa/inet.h>
#include <curl/curl.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PROXY_PORT 8080
#define BUFFER_SIZE 4096

static size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}

int main() {
    int listener_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;

    if (socketpair(AF_INET, SOCK_STREAM, &listener_socket, &new_socket) < 0) {
        perror("socketpair failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PROXY_PORT);

    if (bind(listener_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listener_socket, 10) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    puts("Listening on port 8080...");

    while (true) {
        socklen_t client_len = sizeof(client_addr);
        new_socket = accept(listener_socket, (struct sockaddr *)&client_addr, &client_len);

        if (new_socket < 0) {
            perror("accept failed");
            continue;
        }

        pid_t child_pid = fork();

        if (child_pid < 0) {
            perror("fork failed");
            close(new_socket);
            continue;
        }

        if (child_pid > 0) { // Parent process
            close(new_socket);
            continue;
        }

        close(listener_socket); // Child process

        CURL *curl;
        CURLcode res;

        curl = curl_easy_init();

        if (curl) {
            FILE *fp = fdopen(new_socket, "wb");

            curl_easy_setopt(curl, CURLOPT_URL, "http://www.example.com");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
            }

            curl_easy_cleanup(curl);
            fclose(fp);
            exit(EXIT_SUCCESS);
        }

        close(new_socket);
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}