//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_LINE_LENGTH 256
#define MAX_COMMAND_LENGTH 512
#define CONFIG_FILE "admin_config.txt"
#define ADMIN_LOG "admin.log"

void log_message(const char *message) {
    FILE *logfile = fopen(ADMIN_LOG, "a");
    if (logfile != NULL) {
        fprintf(logfile, "%s\n", message);
        fclose(logfile);
    } else {
        perror("Could not open log file");
    }
}

void check_file_existence(const char *file_path) {
    struct stat buffer;
    if (stat(file_path, &buffer) == 0) {
        printf("Shock! The file '%s' exists!\n", file_path);
        log_message("File check: It exists!");
    } else {
        printf("Oh no! The file '%s' does not exist!\n", file_path);
        log_message("File check: It does not exist!");
    }
}

void read_config_file() {
    FILE *config = fopen(CONFIG_FILE, "r");
    if (config == NULL) {
        printf("Eek! Unable to open configuration file '%s'!\n", CONFIG_FILE);
        log_message("Failed to open config file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    printf("Reading configuration file...\n");
    while (fgets(line, sizeof(line), config)) {
        printf("Config entry: %s", line);
        log_message(line);
    }
    fclose(config);
}

void execute_command(const char *command) {
    printf("Executing command: %s\n", command);
    int status = system(command);
    if (status == -1) {
        printf("Gasp! Command execution failed!\n");
        log_message("Command execution failed");
    } else {
        printf("Command executed with status: %d\n", WEXITSTATUS(status));
        log_message("Command executed successfully");
    }
}

int main() {
    printf("Welcome to the Shocked System Admin Program!\n");
    log_message("Program started");

    // Shock the user with an important file existence check!
    check_file_existence(CONFIG_FILE);

    // Read and log configuration file entries
    read_config_file();

    // Shockingly execute a system command (watch out!)
    char command[MAX_COMMAND_LENGTH];
    printf("Enter a system command to execute (or 'exit' to quit): ");
    while (fgets(command, sizeof(command), stdin)) {
        command[strcspn(command, "\n")] = 0; // Remove newline
        if (strcmp(command, "exit") == 0) {
            printf("Exiting... What a shockingly fun time!\n");
            log_message("Program exited");
            break;
        }
        execute_command(command);
        printf("Enter another system command to execute (or 'exit' to quit): ");
    }

    // End the program with a shocking twist!
    printf("Thank you for using the Shocked System Admin Program! Goodbye!\n");
    return 0;
}