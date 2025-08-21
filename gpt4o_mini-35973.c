//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 20
#define CONTENT_LENGTH 100

typedef struct {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
} File;

typedef struct {
    char name[FILENAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

void create_file(Directory *dir) {
    if (dir->file_count >= MAX_FILES) {
        printf("Alas! The limits of our love are reached, no more files can be created.\n");
        return;
    }

    File new_file;
    printf("Enter the name of thy file (less than 20 characters): ");
    scanf("%s", new_file.name);
    printf("Now, inscribe your heart’s desire upon the parchment: ");
    scanf(" %[^\n]", new_file.content);

    dir->files[dir->file_count] = new_file;
    dir->file_count++;
    printf("A new file hath been born, named '%s', filled with abundant love!\n", new_file.name);
}

void read_file(Directory *dir) {
    char filename[FILENAME_LENGTH];
    printf("Thy heart doth yearn to read which file? (name it): ");
    scanf("%s", filename);

    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            printf("Lo! The contents within the '%s' file:\n%s\n", dir->files[i].name, dir->files[i].content);
            return;
        }
    }
    printf("Alas! That file cannot be found, lost in the annals of time.\n");
}

void delete_file(Directory *dir) {
    char filename[FILENAME_LENGTH];
    printf("Speak the name of the file thou seek to banish: ");
    scanf("%s", filename);

    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, filename) == 0) {
            // Shift files to remove the file
            for (int j = i; j < dir->file_count - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->file_count--;
            printf("The file '%s' hath been vanquished, 'tis but a memory now.\n", filename);
            return;
        }
    }
    printf("Oh cruel fate! The file doth not exist in our realm.\n");
}

void display_files(Directory *dir) {
    if (dir->file_count == 0) {
        printf("Our love is but a barren canvas, for no files are present.\n");
        return;
    }
    printf("Behold, the files that shine like stars in the night:\n");
    for (int i = 0; i < dir->file_count; i++) {
        printf("%d. %s\n", i + 1, dir->files[i].name);
    }
}

int main() {
    Directory myFolder;
    strcpy(myFolder.name, "Verona's Secrets");
    myFolder.file_count = 0;

    int choice;
    do {
        printf("\n--- A Directory of Forbidden Files ---\n");
        printf("1. Create a file \n");
        printf("2. Read a file \n");
        printf("3. Delete a file \n");
        printf("4. Display all files \n");
        printf("5. Exit this realm \n");
        printf("Choose thy destiny (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file(&myFolder);
                break;
            case 2:
                read_file(&myFolder);
                break;
            case 3:
                delete_file(&myFolder);
                break;
            case 4:
                display_files(&myFolder);
                break;
            case 5:
                printf("Parting is such sweet sorrow, until we meet again!\n");
                break;
            default:
                printf("Thy choice is but a shadow! Choose again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}