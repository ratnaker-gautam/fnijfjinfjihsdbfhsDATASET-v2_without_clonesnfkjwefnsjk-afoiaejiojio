//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define BUFFER_SIZE 1024
#define DELAY 100

typedef struct {
    char *command;
    struct command_struct *next;
} command_struct;

command_struct *head = NULL;

void execute_commands() {
    command_struct *current_command = head;

    while (current_command!= NULL) {
        system(current_command->command);
        current_command = current_command->next;
    }
}

void add_command(char *command) {
    command_struct *new_command = (command_struct *) malloc(sizeof(command_struct));

    if (new_command == NULL) {
        printf("Error: could not allocate memory\n");
        return;
    }

    strcpy(new_command->command, command);
    new_command->next = NULL;

    if (head == NULL) {
        head = new_command;
    } else {
        command_struct *temp = head;

        while (temp->next!= NULL) {
            temp = temp->next;
        }

        temp->next = new_command;
    }
}

void *read_input(void *arg) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while (TRUE) {
        bytes_read = read(0, buffer, BUFFER_SIZE);

        if (bytes_read <= 0) {
            break;
        }

        buffer[bytes_read - 1] = '\0';

        if (strcmp(buffer, "exit\n") == 0) {
            break;
        }

        add_command(buffer);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    int fd;

    fd = open("/dev/ttyS0", O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error: could not open serial port\n");
        return 1;
    }

    struct termios options;
    memset(&options, 0, sizeof(options));

    options.c_cflag = B9600 | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;

    tcsetattr(fd, TCSANOW, &options);

    pthread_create(&thread_id, NULL, read_input, NULL);

    while (TRUE) {
        execute_commands();
        usleep(DELAY);
    }

    close(fd);

    return 0;
}