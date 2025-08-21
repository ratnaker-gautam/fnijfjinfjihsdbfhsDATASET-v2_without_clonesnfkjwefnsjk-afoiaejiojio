//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 30
#define MAX_FILE_CONTENTS_LENGTH 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char contents[MAX_FILE_CONTENTS_LENGTH];
    time_t timestamp;
} file_t;

int num_files = 0;
file_t files[MAX_FILES];

void create_file(char* name, char* contents) {
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].contents, contents);
    files[num_files].timestamp = time(NULL);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            num_files--;
            memmove(&files[i], &files[i+1], sizeof(file_t)*(num_files-i-1));
            break;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            break;
        }
    }
}

void print_files() {
    int i;
    for(i=0; i<num_files; i++) {
        printf("%s (%ld bytes) - %s\n", files[i].name, strlen(files[i].contents), ctime(&files[i].timestamp));
    }
}

int main() {
    srand(time(NULL));

    create_file("README.md", "This is a post-apocalyptic file system simulation.\n");
    create_file("SURVIVAL_GUIDE.txt", "1. Find food and water.\n2. Build shelter.\n3. Avoid radiation.\n4. Stay alive.\n");
    create_file("DIARY.log", "Day 1: The world has ended. I am alone.\nDay 2: Found some canned food in an abandoned store.\nDay 3: Built a shelter out of scrap metal and wood.\nDay 4: Discovered a group of survivors. They seem friendly.\n");

    print_files();

    rename_file("SURVIVAL_GUIDE.txt", "RULES_TO_LIVE_BY.txt");

    delete_file("README.md");

    print_files();

    return 0;
}