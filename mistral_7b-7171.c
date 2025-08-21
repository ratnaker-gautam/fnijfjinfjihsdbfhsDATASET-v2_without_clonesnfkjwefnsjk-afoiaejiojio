//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 4096

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    ssize_t n;
    char *url = "http://example.com";

    puts("🌈 Happy HTTP Client 🌈\n");

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        die("Can't create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        die("Invalid address/ Address not supported");
    }
    server_addr.sin_port = htons(80);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Can't connect to remote host");
    }

    puts("💬 Sending request... 💬\n");
    const char *request = "GET %s HTTP/1.1\r\n" "Host: %s\r\n" "User-Agent: Happy-HTTP-Client/1.0\r\n" "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8\r\n" "Accept-Language: en-US,en;q=0.5\r\n" "Connection: keep-alive\r\n\r\n";
    snprintf(buffer, BUFFER_SIZE, request, url, url);
    send(sockfd, buffer, strlen(buffer), 0);

    while ((n = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        if (n > 0) {
            fwrite(buffer, n, 1, stdout);
            puts("\n🌈 More response coming up! 🌈");
        }
    }

    if (n < 0) {
        perror("recv failed");
    }

    close(sockfd);
    puts("\n🏁 Race finished! Check out your console for the result! 🏁");
    return 0;
}