//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define FILE_NAME "game.txt"

void print_intro();
int read_input();
void process_choice(int choice);
void load_file(FILE *file);
void save_file(FILE *file);

int main() {
    int choice;
    FILE *file = fopen(FILE_NAME, "r+");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    print_intro();
    while (1) {
        choice = read_input();
        process_choice(choice);
        save_file(file);
    }

    fclose(file);
    return 0;
}

void print_intro() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("Your mission is to find the hidden treasure.\n");
    printf("To start, please read the instructions in the file.\n");
    printf("Press any key to continue...\n");
    getchar();
    load_file(stdin);
}

int read_input() {
    int choice;
    printf("What would you like to do?\n");
    printf("1. Read the instructions\n");
    printf("2. Go to the forest\n");
    printf("3. Go to the desert\n");
    printf("4. Quit the game\n");
    scanf("%d", &choice);
    return choice;
}

void process_choice(int choice) {
    char temp_str[MAX_LINE_LENGTH];
    switch (choice) {
        case 1:
            printf("Instructions:\n");
            fseek(fileno(stdin), 0, SEEK_SET); // Reset the file pointer to the beginning
            fgets(temp_str, sizeof(temp_str), stdin);
            printf("%s", temp_str);
            break;
        case 2:
            printf("You have entered the forest.\n");
            // Add forest-related functionality here
            break;
        case 3:
            printf("You have entered the desert.\n");
            // Add desert-related functionality here
            break;
        case 4:
            printf("Quitting the game...\n");
            exit(0);
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }
}

void load_file(FILE *file) {
    char temp_str[MAX_LINE_LENGTH];
    while (fgets(temp_str, sizeof(temp_str), file)) {
        printf("%s", temp_str);
    }
}

void save_file(FILE *file) {
    char temp_str[MAX_LINE_LENGTH];
    printf("Enter text to save: ");
    scanf("%s", temp_str);
    fputs(temp_str, file);
}