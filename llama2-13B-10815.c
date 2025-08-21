//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_NAME_LEN 256
#define MAX_LINE_LEN 1024

// Structure to hold the name of the knight and the dragon
typedef struct {
    char name[MAX_NAME_LEN];
    char dragon_name[MAX_NAME_LEN];
} knight_dragon_t;

// Function to read the name of the knight and the dragon from a file
void read_names(knight_dragon_t *knight, knight_dragon_t *dragon, char *file_name) {
    int fd;
    char line[MAX_LINE_LEN];

    // Open the file in read mode
    if ((fd = open(file_name, O_RDONLY)) == -1) {
        perror("Error opening file");
        return;
    }

    // Read the name of the knight and the dragon from the file
    while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        // Check if the line is a name
        if (strncmp(line, "Knight: ", 7) == 0) {
            strcpy(knight->name, line + 7);
        } else if (strncmp(line, "Dragon: ", 7) == 0) {
            strcpy(dragon->name, line + 7);
        }
    }

    // Close the file
    close(fd);
}

// Function to write the name of the knight and the dragon to a file
void write_names(knight_dragon_t *knight, knight_dragon_t *dragon, char *file_name) {
    int fd;
    char line[MAX_LINE_LEN];

    // Open the file in write mode
    if ((fd = open(file_name, O_RDWR)) == -1) {
        perror("Error opening file");
        return;
    }

    // Write the name of the knight and the dragon to the file
    sprintf(line, "Knight: %s\n", knight->name);
    write(fd, line, strlen(line));
    sprintf(line, "Dragon: %s\n", dragon->name);
    write(fd, line, strlen(line));

    // Close the file
    close(fd);
}

int main() {
    // Initialize the knight and dragon structures
    knight_dragon_t knight, dragon;

    // Set the name of the knight and the dragon
    strcpy(knight.name, "Sir Cedric of Tidworth");
    strcpy(dragon.name, "Drakonis the Fierce");

    // Set the name of the file to read and write
    char file_name[] = "knight_dragon.txt";

    // Read the name of the knight and the dragon from the file
    read_names(&knight, &dragon, file_name);

    // Display the name of the knight and the dragon
    printf("The knight's name is: %s\n", knight.name);
    printf("The dragon's name is: %s\n", dragon.name);

    // Write the name of the knight and the dragon to the file
    write_names(&knight, &dragon, file_name);

    // Display the name of the knight and the dragon again
    printf("The knight's name is: %s\n", knight.name);
    printf("The dragon's name is: %s\n", dragon.name);

    return 0;
}