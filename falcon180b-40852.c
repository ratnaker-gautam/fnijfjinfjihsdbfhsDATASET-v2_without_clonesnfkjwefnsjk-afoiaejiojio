//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a valid number
int isnumber(char *str) {
    int i = 0;
    while (str[i]) {
        if (!isdigit(str[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to send a command to the smart home device
void sendcommand(char *command) {
    printf("Sending command: %s\n", command);
}

// Function to handle user input
void handleinput(char *input) {
    char *command = strtok(input, " ");
    if (command == NULL) {
        printf("Invalid input.\n");
        return;
    }
    if (strcmp(command, "light") == 0) {
        char *action = strtok(NULL, " ");
        if (action == NULL) {
            printf("Invalid input.\n");
            return;
        }
        if (strcmp(action, "on") == 0) {
            sendcommand("Turn on the light.");
        } else if (strcmp(action, "off") == 0) {
            sendcommand("Turn off the light.");
        } else if (strcmp(action, "dim") == 0) {
            char *value = strtok(NULL, " ");
            if (value == NULL ||!isnumber(value)) {
                printf("Invalid input.\n");
                return;
            }
            sendcommand("Dim the light to ");
            sendcommand(value);
        } else {
            printf("Invalid input.\n");
            return;
        }
    } else if (strcmp(command, "temperature") == 0) {
        char *action = strtok(NULL, " ");
        if (action == NULL) {
            printf("Invalid input.\n");
            return;
        }
        if (strcmp(action, "up") == 0) {
            sendcommand("Increase the temperature.");
        } else if (strcmp(action, "down") == 0) {
            sendcommand("Decrease the temperature.");
        } else if (strcmp(action, "set") == 0) {
            char *value = strtok(NULL, " ");
            if (value == NULL ||!isnumber(value)) {
                printf("Invalid input.\n");
                return;
            }
            sendcommand("Set the temperature to ");
            sendcommand(value);
        } else {
            printf("Invalid input.\n");
            return;
        }
    } else {
        printf("Invalid command.\n");
    }
}

int main() {
    char input[256];
    while (1) {
        printf("Enter a command: ");
        fgets(input, 256, stdin);
        handleinput(input);
    }
    return 0;
}