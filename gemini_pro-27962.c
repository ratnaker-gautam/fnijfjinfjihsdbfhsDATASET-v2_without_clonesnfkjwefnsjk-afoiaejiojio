//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/epoll.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#define MAX_EVENTS 10

int main(void) {
    int epollfd;
    struct epoll_event event;
    int stdin_fd;
    int temp_fd;
    char buffer[1024];
    int ret;

    // Create an epoll instance
    epollfd = epoll_create1(0);
    if (epollfd == -1) {
        perror("epoll_create1");
        exit(EXIT_FAILURE);
    }

    // Set stdin to non-blocking
    stdin_fd = fileno(stdin);
    fcntl(stdin_fd, F_SETFL, O_NONBLOCK);

    // Add stdin to the epoll instance
    event.events = EPOLLIN;
    event.data.fd = stdin_fd;
    if (epoll_ctl(epollfd, EPOLL_CTL_ADD, stdin_fd, &event) == -1) {
        perror("epoll_ctl");
        exit(EXIT_FAILURE);
    }

    // Open the temperature file
    temp_fd = open("/sys/class/thermal/thermal_zone0/temp", O_RDONLY);
    if (temp_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    // Add the temperature file to the epoll instance
    event.events = EPOLLIN;
    event.data.fd = temp_fd;
    if (epoll_ctl(epollfd, EPOLL_CTL_ADD, temp_fd, &event) == -1) {
        perror("epoll_ctl");
        exit(EXIT_FAILURE);
    }

    // Loop forever, waiting for events
    while (1) {
        // Wait for events
        ret = epoll_wait(epollfd, &event, MAX_EVENTS, -1);
        if (ret == -1) {
            perror("epoll_wait");
            exit(EXIT_FAILURE);
        }

        // Handle stdin events
        if (event.data.fd == stdin_fd) {
            // Read from stdin
            ret = read(stdin_fd, buffer, sizeof(buffer));
            if (ret == -1) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Print the input
            printf("Input: %s\n", buffer);
        }

        // Handle temperature file events
        if (event.data.fd == temp_fd) {
            // Read from the temperature file
            ret = read(temp_fd, buffer, sizeof(buffer));
            if (ret == -1) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Convert the temperature to a float
            float temp = atof(buffer) / 1000.0;

            // Print the temperature
            printf("Temperature: %.2fC\n", temp);
        }
    }

    // Close the temperature file
    close(temp_fd);

    // Close the epoll instance
    close(epollfd);

    return 0;
}