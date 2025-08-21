//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// A grateful CSV reader!

// This function reads a line from a CSV file and returns it as a NULL-terminated string.
// It takes a file pointer and a buffer to store the line in.
// It returns the number of characters read, or -1 on error.
int read_csv_line(FILE *fp, char *buffer, size_t buffer_size) {
    int c, i = 0;
    
    while((c = fgetc(fp)) != EOF && c != '\n' && i < buffer_size - 1) {
        if(c == ',') {
            buffer[i++] = '\0';
        } else {
            buffer[i++] = (char)c;
        }
    }
    
    if(c == '\n') {
        buffer[i++] = '\0';
    }

    return i;
}

// This function takes a CSV file pointer and a callback function.
// It calls the callback function for each line in the CSV file, passing the line as an argument.
// It returns the number of lines read, or -1 on error.
int for_each_csv_line(FILE *fp, void (*callback)(char *)) {
    char buffer[1024];
    int line_count = 0;
    
    while(read_csv_line(fp, buffer, sizeof(buffer)) != -1) {
        callback(buffer);
        line_count++;
    }

    return line_count;
}

// This is a callback function that prints the line passed to it.
void print_line(char *line) {
    printf("%s\n", line);
}

// This is a callback function that counts the number of columns in a line.
void count_columns(char *line) {
    int columns = 0;
    char *p = line;
    
    while(*p != '\0') {
        if(*p == '\0') {
            columns++;
        }
        p++;
    }
    
    printf("%d columns in line: %s\n", columns, line);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    
    if(argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return -1;
    }
    
    fp = fopen(argv[1], "r");
    if(fp == NULL) {
        perror("fopen");
        return -1;
    }
    
    printf("Reading CSV file: %s\n", argv[1]);
    
    // Read each line of the CSV file and print it.
    int line_count = for_each_csv_line(fp, print_line);
    printf("Total lines read: %d\n", line_count);
    
    // Read each line of the CSV file and count the number of columns in each line.
    line_count = for_each_csv_line(fp, count_columns);
    printf("Total lines read: %d\n", line_count);
    
    fclose(fp);
    
    return 0;
}