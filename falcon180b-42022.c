//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_NAME];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME);
            memset(files[i].content, 0, MAX_FILE_NAME);
            num_files--;
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void view_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File Name: %s\n", files[i].name);
            printf("File Content: %s\n", files[i].content);
            break;
        }
    }
}

int main() {
    create_file("survival_guide.txt", "In a post-apocalyptic world, survival is key. This guide will teach you how to find food, water, and shelter.");
    create_file("weapon_list.txt", "List of weapons found in the wasteland: guns, knives, explosives.");
    create_file("enemy_ Intel.txt", "Intel on enemy factions: Raiders, Mutants, Robots.");
    view_file("survival_guide.txt");
    rename_file("survival_guide.txt", "post_apocalypse_survival.txt");
    delete_file("weapon_list.txt");
    view_file("post_apocalypse_survival.txt");
    return 0;
}