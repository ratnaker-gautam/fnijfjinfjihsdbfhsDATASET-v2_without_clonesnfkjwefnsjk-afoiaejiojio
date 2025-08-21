//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void printColor(int colorCode, const char *message) {
    printf("\033[1;%dm%s\033[0m\n", colorCode, message);
}

void pingHost(const char *host) {
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        char command[100];
        snprintf(command, sizeof(command), "ping -c 4 %s", host);
        execlp("sh", "sh", "-c", command, NULL);
        perror("execlp failed");
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        perror("Fork failed");
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            int exitStatus = WEXITSTATUS(status);
            if (exitStatus == 0) {
                printColor(32, "Ping successful! Enjoy your network! 😊");
            } else {
                printColor(31, "Ping failed! Something went wrong! 😢");
            }
        }
    }
}

void monitorQoS() {
    printColor(36, "Welcome to the Joyful QoS Monitor! 🎉");
    printColor(34, "Let's check your network quality! 🌐");

    const char *host = "8.8.8.8"; // Google DNS server
    printColor(33, "Pinging google.com to check latency and packet loss...");
    pingHost(host);

    printColor(35, "Thank you for using our network QoS Monitor! Have a great day! 🌈");
}

int main() {
    monitorQoS();
    return 0;
}