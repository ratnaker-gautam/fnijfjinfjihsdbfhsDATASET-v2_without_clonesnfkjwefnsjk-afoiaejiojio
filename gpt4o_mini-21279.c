//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

void create_file(const char *filepath) {
    int fd = open(filepath, O_CREAT | O_WRONLY, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }
    close(fd);
}

void write_to_file(const char *filepath, const char *data) {
    int fd = open(filepath, O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }
    write(fd, data, strlen(data));
    write(fd, "\n", 1);
    close(fd);
}

void read_file(const char *filepath) {
    char buffer[256];
    int fd = open(filepath, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file for reading");
        exit(EXIT_FAILURE);
    }
    while (read(fd, buffer, sizeof(buffer) - 1) > 0) {
        printf("%s", buffer);
    }
    close(fd);
}

void delete_file(const char *filepath) {
    if (unlink(filepath) == -1) {
        perror("Error deleting file");
        exit(EXIT_FAILURE);
    }
}

void mathematical_operations(int a, int b) {
    printf("Mathematical Operations on %d and %d:\n", a, b);
    printf("Addition: %d + %d = %d\n", a, b, a + b);
    printf("Subtraction: %d - %d = %d\n", a, b, a - b);
    printf("Multiplication: %d * %d = %d\n", a, b, a * b);
    if (b != 0) {
        printf("Division: %d / %d = %.2f\n", a, b, (float)a / b);
    } else {
        printf("Division: Division by zero is undefined.\n");
    }
    printf("\n");
}

int main() {
    const char *filepath = "log.txt";
    create_file(filepath);

    int num1, num2;
    for (num1 = 1; num1 <= 10; num1++) {
        for (num2 = 1; num2 <= 10; num2++) {
            mathematical_operations(num1, num2);
            char log_entry[256];
            sprintf(log_entry, "Processed: %d with %d", num1, num2);
            write_to_file(filepath, log_entry);
        }
    }

    printf("Log file contents:\n");
    read_file(filepath);
    
    delete_file(filepath);
    printf("Log file deleted successfully.\n");
    
    return 0;
}