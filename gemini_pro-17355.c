//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: shocked
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024
#define MAX_BLOCKS 1024
#define BLOCK_SIZE 512

typedef struct {
    char *name;
    int size;
    int blocks[MAX_FILE_SIZE / BLOCK_SIZE];
    int num_blocks;
} File;

typedef struct {
    File files[MAX_FILES];
    int num_files;
    int free_blocks[MAX_BLOCKS];
    int num_free_blocks;
} FileSystem;

FileSystem fs;

void init_file_system() {
    // Initialize the file system
    fs.num_files = 0;
    fs.num_free_blocks = MAX_BLOCKS;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        fs.free_blocks[i] = i;
    }
}

void create_file(char *name, int size) {
    // Create a new file
    if (fs.num_files >= MAX_FILES) {
        printf("Error: Too many files!\n");
        return;
    }

    if (size > MAX_FILE_SIZE) {
        printf("Error: File size too large!\n");
        return;
    }

    File *file = &fs.files[fs.num_files++];
    file->name = strdup(name);
    file->size = size;
    file->num_blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;

    // Allocate blocks for the file
    for (int i = 0; i < file->num_blocks; i++) {
        if (fs.num_free_blocks == 0) {
            printf("Error: No free blocks!\n");
            return;
        }

        int block_index = fs.free_blocks[--fs.num_free_blocks];
        file->blocks[i] = block_index;
    }
}

void delete_file(char *name) {
    // Delete a file
    for (int i = 0; i < fs.num_files; i++) {
        File *file = &fs.files[i];
        if (strcmp(file->name, name) == 0) {
            // Free the blocks used by the file
            for (int j = 0; j < file->num_blocks; j++) {
                fs.free_blocks[fs.num_free_blocks++] = file->blocks[j];
            }

            // Remove the file from the file system
            fs.num_files--;
            memmove(&fs.files[i], &fs.files[i + 1], (fs.num_files - i) * sizeof(File));
            return;
        }
    }

    printf("Error: File not found!\n");
}

void write_file(char *name, char *data, int size) {
    // Write data to a file
    for (int i = 0; i < fs.num_files; i++) {
        File *file = &fs.files[i];
        if (strcmp(file->name, name) == 0) {
            if (size > file->size) {
                printf("Error: File size too large!\n");
                return;
            }

            // Write the data to the file's blocks
            for (int j = 0; j < size; j++) {
                char *block = (char *) (fs.free_blocks[file->blocks[j / BLOCK_SIZE]] + (j % BLOCK_SIZE));
                *block = data[j];
            }

            return;
        }
    }

    printf("Error: File not found!\n");
}

void read_file(char *name, char *data, int size) {
    // Read data from a file
    for (int i = 0; i < fs.num_files; i++) {
        File *file = &fs.files[i];
        if (strcmp(file->name, name) == 0) {
            if (size > file->size) {
                printf("Error: File size too large!\n");
                return;
            }

            // Read the data from the file's blocks
            for (int j = 0; j < size; j++) {
                char *block = (char *) (fs.free_blocks[file->blocks[j / BLOCK_SIZE]] + (j % BLOCK_SIZE));
                data[j] = *block;
            }

            return;
        }
    }

    printf("Error: File not found!\n");
}

int main() {
    init_file_system();

    create_file("file1", 1024);
    write_file("file1", "Hello world!", 12);

    char data[1024];
    read_file("file1", data, 12);

    printf("%s\n", data);

    delete_file("file1");

    return 0;
}