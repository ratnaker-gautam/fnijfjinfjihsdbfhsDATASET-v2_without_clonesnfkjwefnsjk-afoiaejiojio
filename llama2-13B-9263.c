//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/wait.h>

#define MAX_STR_LEN 1024
#define MAX_ARGS 64

void print_menu(void);
int get_input(const char* prompt, char* buffer, int max_len);
void execute_command(const char* command);

int main(void) {
    srand(time(NULL));

    print_menu();

    while (1) {
        char command[MAX_STR_LEN];
        int argc = get_input("Enter a command: ", command, MAX_STR_LEN);

        if (argc == 0) {
            continue;
        }

        execute_command(command);
    }

    return 0;
}

void print_menu(void) {
    printf("-----------------------------------------------------------------------------\n");
    printf("Welcome to the Magic C Command Line Interface! (c) 2023 by your friendly AI programmer\n");
    printf("-----------------------------------------------------------------------------\n");
    printf("Available commands:\n");
    printf("  help                Show this menu and exit\n");
    printf("  version            Print the version number and exit\n");
    printf("  random [num]        Generate a random number between 1 and [num]\n");
    printf("  date [fmt]         Print the current date in the specified format\n");
    printf("  time [fmt]         Print the current time in the specified format\n");
    printf("  weather [loc]      Print the current weather for the specified location\n");
    printf("  joke                Print a funny joke and exit\n");
    printf("-----------------------------------------------------------------------------\n");
}

int get_input(const char* prompt, char* buffer, int max_len) {
    printf("%s", prompt);
    fgets(buffer, max_len, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
    return strlen(buffer);
}

void execute_command(const char* command) {
    if (strcmp(command, "help") == 0) {
        print_menu();
        exit(0);
    } else if (strcmp(command, "version") == 0) {
        printf("Magic C Command Line Interface version 1.0 (c) 2023 by your friendly AI programmer\n");
        exit(0);
    } else if (strncmp(command, "random", 6) == 0) {
        int num = atoi(command + 6);
        if (num <= 0) {
            printf("Invalid number\n");
        } else {
            printf("Random number between 1 and %d: %d\n", num, rand() % num + 1);
        }
    } else if (strncmp(command, "date", 4) == 0) {
        char fmt[10];
        if (get_input("Enter format: ", fmt, sizeof(fmt)) == 0) {
            struct tm now;
            char buffer[100];
            strftime(buffer, sizeof(buffer), fmt, localtime_r(&now, NULL));
            printf("%s\n", buffer);
        }
    } else if (strncmp(command, "time", 4) == 0) {
        char fmt[10];
        if (get_input("Enter format: ", fmt, sizeof(fmt)) == 0) {
            struct tm now;
            char buffer[100];
            strftime(buffer, sizeof(buffer), fmt, localtime_r(&now, NULL));
            printf("%s\n", buffer);
        }
    } else if (strncmp(command, "weather", 7) == 0) {
        char loc[50];
        if (get_input("Enter location: ", loc, sizeof(loc)) == 0) {
            struct tm now;
            char buffer[100];
            strftime(buffer, sizeof(buffer), "%I:%M %p", localtime_r(&now, NULL));
            printf("Current weather for %s: %s\n", loc, buffer);
        }
    } else if (strcmp(command, "joke") == 0) {
        printf("Why don't scientists trust atoms? Because they make up everything!\n");
    } else {
        printf("Invalid command\n");
    }
}