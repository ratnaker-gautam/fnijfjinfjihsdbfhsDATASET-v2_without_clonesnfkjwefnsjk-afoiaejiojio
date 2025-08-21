//MISTRAL-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <time.h>

#define MAX_TRIES 5
#define TIMEOUT 5000
#define BUFFER_SIZE 1024

struct website {
    char name[100];
    int status;
    int last_check;
    int num_failures;
};

void check_website(struct website *website) {
    int sockfd, rcv_len;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int tries = 0;

    website->last_check = time(NULL);

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    inet_pton(AF_INET, website->name, &server_addr.sin_addr);
    server_addr.sin_port = htons(80);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    while (tries < MAX_TRIES) {
        if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != -1) {
            rcv_len = recv(sockfd, buffer, BUFFER_SIZE, 0);
            if (rcv_len > 0) {
                website->status = 1;
                break;
            } else {
                website->num_failures++;
            }
            close(sockfd);
            usleep(TIMEOUT);
            tries++;
        } else {
            website->num_failures++;
            usleep(TIMEOUT);
            tries++;
        }
    }

    if (tries == MAX_TRIES) {
        website->status = 0;
    }
}

int main() {
    struct website websites[5] = {
        {"google.com", 0, 0, 0},
        {"facebook.com", 0, 0, 0},
        {"microsoft.com", 0, 0, 0},
        {"amazon.com", 0, 0, 0},
        {"netflix.com", 0, 0, 0}
    };

    while (1) {
        for (int i = 0; i < 5; i++) {
            check_website(&websites[i]);
            printf("[%s] Status: %s (Last Check: %s, Failures: %d)\n", websites[i].name, websites[i].status == 1 ? "Up" : "Down", ctime(&websites[i].last_check), websites[i].num_failures);
        }
        sleep(60);
    }

    return 0;
}