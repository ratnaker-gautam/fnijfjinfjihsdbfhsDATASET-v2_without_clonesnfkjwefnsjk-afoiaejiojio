//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8000
#define BUFFER_SIZE 1024

char *lights[4] = {"Living Room", "Bedroom", "Kitchen", "Bathroom"};
int light_status[4] = {0, 0, 0, 0};

void send_response(int sockfd, char *response) {
    write(sockfd, response, strlen(response));
}

void toggle_light(int sockfd, char *light_name) {
    int i;
    for (i = 0; i < 4; i++) {
        if (strcmp(light_name, lights[i]) == 0) {
            light_status[i] = !light_status[i];
            char *response = malloc(BUFFER_SIZE);
            sprintf(response, "Light %s is now %s.", light_name, light_status[i] ? "ON" : "OFF");
            send_response(sockfd, response);
            free(response);
            return;
        }
    }

    char *response = malloc(BUFFER_SIZE);
    sprintf(response, "Unknown light: %s", light_name);
    send_response(sockfd, response);
    free(response);
}

void get_light_status(int sockfd, char *light_name) {
    int i;
    for (i = 0; i < 4; i++) {
        if (strcmp(light_name, lights[i]) == 0) {
            char *response = malloc(BUFFER_SIZE);
            sprintf(response, "Light %s is currently %s.", light_name, light_status[i] ? "ON" : "OFF");
            send_response(sockfd, response);
            free(response);
            return;
        }
    }

    char *response = malloc(BUFFER_SIZE);
    sprintf(response, "Unknown light: %s", light_name);
    send_response(sockfd, response);
    free(response);
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error on accept");
            continue;
        }

        char buffer[BUFFER_SIZE];
        read(newsockfd, buffer, BUFFER_SIZE);

        char *command = strtok(buffer, " ");
        char *light_name = strtok(NULL, " ");

        if (strcmp(command, "toggle") == 0) {
            toggle_light(newsockfd, light_name);
        } else if (strcmp(command, "status") == 0) {
            get_light_status(newsockfd, light_name);
        } else {
            char *response = malloc(BUFFER_SIZE);
            sprintf(response, "Invalid command: %s", command);
            send_response(newsockfd, response);
            free(response);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}