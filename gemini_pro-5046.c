//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct file_entry {
    char filename[256];
    int size;
    char data[1024];
};

struct file_system {
    struct file_entry files[100];
    int num_files;
};

struct file_system fs;

void load_file_system() {
    FILE *fp = fopen("file_system.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file system file.\n");
        return;
    }

    fread(&fs, sizeof(fs), 1, fp);
    fclose(fp);
}

void save_file_system() {
    FILE *fp = fopen("file_system.dat", "wb");
    if (fp == NULL) {
        printf("Error opening file system file.\n");
        return;
    }

    fwrite(&fs, sizeof(fs), 1, fp);
    fclose(fp);
}

void list_files() {
    printf("Files:\n");
    for (int i = 0; i < fs.num_files; i++) {
        printf("%s\n", fs.files[i].filename);
    }
}

void create_file(char *filename) {
    if (fs.num_files >= sizeof(fs.files) / sizeof(fs.files[0])) {
        printf("Error: File system is full.\n");
        return;
    }

    strcpy(fs.files[fs.num_files].filename, filename);
    fs.files[fs.num_files].size = 0;

    fs.num_files++;

    save_file_system();
}

void delete_file(char *filename) {
    int index = -1;
    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: File not found.\n");
        return;
    }

    for (int i = index; i < fs.num_files - 1; i++) {
        fs.files[i] = fs.files[i + 1];
    }

    fs.num_files--;

    save_file_system();
}

void write_file(char *filename, char *data) {
    int index = -1;
    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: File not found.\n");
        return;
    }

    strcpy(fs.files[index].data, data);
    fs.files[index].size = strlen(data);

    save_file_system();
}

void read_file(char *filename) {
    int index = -1;
    for (int i = 0; i < fs.num_files; i++) {
        if (strcmp(fs.files[i].filename, filename) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: File not found.\n");
        return;
    }

    printf("%s\n", fs.files[index].data);
}

int main() {
    load_file_system();

    list_files();

    create_file("test.txt");
    write_file("test.txt", "Hello, world!");
    read_file("test.txt");
    delete_file("test.txt");

    save_file_system();

    return 0;
}