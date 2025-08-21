//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILE_NAME_LENGTH 50

typedef struct {
    char name[FILE_NAME_LENGTH];
    int deleted; // 1 for deleted, 0 for active
} File;

File file_system[MAX_FILES]; // Simulated file system
int file_count = 0;

// Function to create and delete files
void create_file(char *name) {
    if (file_count < MAX_FILES) {
        strcpy(file_system[file_count].name, name);
        file_system[file_count].deleted = 0; // mark as active
        file_count++;
        printf("🎉 Created file: %s\n", name);
    } else {
        printf("💔 Can't create more files, the system is full!\n");
    }
}

void delete_file(char *name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_system[i].name, name) == 0 && file_system[i].deleted == 0) {
            file_system[i].deleted = 1; // mark as deleted
            printf("💔 Deleted file: %s\n", name);
            return;
        }
    }
    printf("😢 File '%s' not found or already deleted!\n", name);
}

// Function to list all files
void list_files() {
    printf("📁 Listing files:\n");
    for (int i = 0; i < file_count; i++) {
        if (file_system[i].deleted == 0) {
            printf(" - %s (Active)\n", file_system[i].name);
        } else {
            printf(" - %s (Deleted)\n", file_system[i].name);
        }
    }
}

// Function to recover deleted files
void recover_file(char *name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_system[i].name, name) == 0 && file_system[i].deleted == 1) {
            file_system[i].deleted = 0; // mark as recovered
            printf("🎉 Recovered file: %s\n", name);
            return;
        }
    }
    printf("😢 File '%s' cannot be recovered because it was not deleted!\n", name);
}

// Main function to drive the program
int main() {
    printf("🌟 Welcome to the Happy Data Recovery Tool! 🌟\n\n");

    create_file("document.txt");
    create_file("image.png");
    create_file("presentation.pptx");
    create_file("notes.txt");

    list_files();

    printf("\n🤖 Oh no! Let's delete a file!\n");
    delete_file("notes.txt");
    list_files();

    printf("\n🤖 Let's try to recover that deleted file!\n");
    recover_file("notes.txt");
    list_files();

    printf("\n✨ Let's create a few more files!\n");
    create_file("travels.pdf");
    create_file("todo.txt");
    list_files();

    printf("\n🗑 Let's delete all files in a row!\n");
    delete_file("image.png");
    delete_file("travels.pdf");
    delete_file("presentation.pptx");
    delete_file("document.txt");
    
    list_files();

    printf("\n🧞 Let's recover everything back to life!\n");
    recover_file("image.png");
    recover_file("travels.pdf");
    recover_file("presentation.pptx");
    recover_file("document.txt");
    
    list_files();

    printf("\n🎉 Thank you for using the Happy Data Recovery Tool! Have a great day! 🎉\n");
    return 0;
}