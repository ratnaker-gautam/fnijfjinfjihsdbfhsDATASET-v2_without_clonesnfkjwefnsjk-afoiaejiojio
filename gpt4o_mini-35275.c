//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 10
#define FILE_NAME_LENGTH 20

typedef struct {
    char name[FILE_NAME_LENGTH];
    int is_open;
    int drama_level; // Drama level ranges from 0 to 10
} File;

void open_file(File *file) {
    if (file->is_open) {
        printf("File %s is already open! Drama continues!\n", file->name);
    } else {
        file->is_open = 1;
        file->drama_level = rand() % 11; // Random drama from 0 to 10
        if (file->drama_level > 5) {
            printf("Opening file %s with HIGH DRAMA %d! Buckle up!\n", file->name, file->drama_level);
        } else {
            printf("Opened file %s, its drama is a mellow %d.\n", file->name, file->drama_level);
        }
    }
}

void close_file(File *file) {
    if (!file->is_open) {
        printf("File %s was never opened! Drama alert!\n", file->name);
    } else {
        printf("Closing file %s... Phew, what a rollercoaster of drama %d!\n", file->name, file->drama_level);
        file->is_open = 0;
        file->drama_level = 0; // Reset drama level upon closing
    }
}

void list_files(File files[], int count) {
    printf("--- File List ---\n");
    for (int i = 0; i < count; i++) {
        if (files[i].is_open) {
            printf("File %s (Open, Drama Level: %d)\n", files[i].name, files[i].drama_level);
        } else {
            printf("File %s (Closed)\n", files[i].name);
        }
    }
    printf("-----------------\n");
}

int choose_random_file(File files[], int count) {
    return rand() % count;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    File files[MAX_FILES];
    char file_names[MAX_FILES][FILE_NAME_LENGTH] = {
        "DramaQueen.txt",
        "Meh.txt",
        "Overreactor.doc",
        "ProceedWithCaution.log",
        "ThisIsFine.pdf",
        "AllTheFeels.rtf",
        "Unsynchronized.js",
        "WhatCouldGoWrong.java",
        "PanicButton.cfg",
        "Yeet.mp3"
    };

    // Initialize files
    for (int i = 0; i < MAX_FILES; i++) {
        strncpy(files[i].name, file_names[i], FILE_NAME_LENGTH);
        files[i].is_open = 0; // All files start closed
        files[i].drama_level = 0; // Initially no drama
    }
    
    char command[50];
    while (1) {
        printf("Enter a command (open, close, list, exit): ");
        scanf("%s", command);

        if (strcmp(command, "open") == 0) {
            int file_index = choose_random_file(files, MAX_FILES);
            open_file(&files[file_index]);
        } else if (strcmp(command, "close") == 0) {
            int file_index = choose_random_file(files, MAX_FILES);
            close_file(&files[file_index]);
        } else if (strcmp(command, "list") == 0) {
            list_files(files, MAX_FILES);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting... Remember, files are like drama queens, they can be exhausting! Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Try 'open', 'close', 'list', or 'exit'!\n");
        }
    }

    return 0;
}