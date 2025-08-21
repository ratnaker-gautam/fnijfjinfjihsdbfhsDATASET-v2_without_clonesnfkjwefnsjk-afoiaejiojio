//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100

struct File {
   char name[20];
   int size;
   char contents[100];
};

struct Directory {
   int num_files;
   struct File files[MAX_FILES];
};

void create_file(struct Directory* dir, char* name, int size, char* contents) {
   struct File* file = &dir->files[dir->num_files];
   strcpy(file->name, name);
   file->size = size;
   strcpy(file->contents, contents);
   dir->num_files++;
}

void delete_file(struct Directory* dir, char* name) {
   int i;
   for (i = 0; i < dir->num_files; i++) {
      if (strcmp(dir->files[i].name, name) == 0) {
         dir->num_files--;
         break;
      }
   }
}

void list_files(struct Directory* dir) {
   int i;
   for (i = 0; i < dir->num_files; i++) {
      printf("%s\t%d bytes\n", dir->files[i].name, dir->files[i].size);
   }
}

void read_file(struct Directory* dir, char* name, char* buffer) {
   int i;
   for (i = 0; i < dir->num_files; i++) {
      if (strcmp(dir->files[i].name, name) == 0) {
         strcpy(buffer, dir->files[i].contents);
         break;
      }
   }
}

void write_file(struct Directory* dir, char* name, char* contents) {
   int i;
   for (i = 0; i < dir->num_files; i++) {
      if (strcmp(dir->files[i].name, name) == 0) {
         strcpy(dir->files[i].contents, contents);
         break;
      }
   }
}

int main() {
   struct Directory root;
   root.num_files = 0;
   create_file(&root, "test.txt", 10, "Hello, world!");
   list_files(&root);
   read_file(&root, "test.txt", "buffer");
   printf("%s\n", "buffer");
   write_file(&root, "test.txt", "New contents");
   list_files(&root);
   delete_file(&root, "test.txt");
   return 0;
}