//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Constants
#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 100

// Global variables
int num_lines = 0;
char lines[MAX_NUM_LINES][MAX_LINE_LENGTH];

// Function to read the boot order file
void read_boot_order_file(char *filename) {
    // Open the file
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Read the file line by line
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fd) != NULL) {
        // Remove the newline character
        line[strcspn(line, "\n")] = '\0';

        // Add the line to the list of lines
        strcpy(lines[num_lines], line);
        num_lines++;
    }

    // Close the file
    close(fd);
}

// Function to write the boot order file
void write_boot_order_file(char *filename) {
    // Open the file
    int fd = open(filename, O_WRONLY | O_TRUNC | O_CREAT, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Write the lines to the file
    for (int i = 0; i < num_lines; i++) {
        write(fd, lines[i], strlen(lines[i]));
        write(fd, "\n", 1);
    }

    // Close the file
    close(fd);
}

// Function to move a line up in the boot order
void move_line_up(int line_num) {
    // Check if the line is already at the top
    if (line_num == 0) {
        return;
    }

    // Swap the line with the one above it
    char temp[MAX_LINE_LENGTH];
    strcpy(temp, lines[line_num - 1]);
    strcpy(lines[line_num - 1], lines[line_num]);
    strcpy(lines[line_num], temp);
}

// Function to move a line down in the boot order
void move_line_down(int line_num) {
    // Check if the line is already at the bottom
    if (line_num == num_lines - 1) {
        return;
    }

    // Swap the line with the one below it
    char temp[MAX_LINE_LENGTH];
    strcpy(temp, lines[line_num + 1]);
    strcpy(lines[line_num + 1], lines[line_num]);
    strcpy(lines[line_num], temp);
}

// Function to print the boot order
void print_boot_order() {
    for (int i = 0; i < num_lines; i++) {
        printf("%d: %s\n", i + 1, lines[i]);
    }
}

// Function to get user input
int get_user_input() {
    int choice;

    printf("Enter your choice:\n");
    printf("1: Move a line up\n");
    printf("2: Move a line down\n");
    printf("3: Print the boot order\n");
    printf("4: Quit\n");

    scanf("%d", &choice);

    return choice;
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user specified a boot order file
    if (argc != 2) {
        printf("Usage: %s <boot order file>\n", argv[0]);
        exit(1);
    }

    // Read the boot order file
    read_boot_order_file(argv[1]);

    // Display the current boot order
    print_boot_order();

    // Get user input
    int choice;
    do {
        choice = get_user_input();

        switch (choice) {
            case 1:
                // Get the line number to move up
                int line_num_up;
                printf("Enter the line number to move up: ");
                scanf("%d", &line_num_up);

                // Move the line up
                move_line_up(line_num_up - 1);

                // Display the updated boot order
                print_boot_order();
                break;
            case 2:
                // Get the line number to move down
                int line_num_down;
                printf("Enter the line number to move down: ");
                scanf("%d", &line_num_down);

                // Move the line down
                move_line_down(line_num_down - 1);

                // Display the updated boot order
                print_boot_order();
                break;
            case 3:
                // Display the boot order
                print_boot_order();
                break;
            case 4:
                // Quit the program
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
        }
    } while (choice != 4);

    // Write the updated boot order file
    write_boot_order_file(argv[1]);

    return 0;
}