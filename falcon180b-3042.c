//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 100000

typedef struct {
    char text[MAX_LINE_LENGTH];
    int line_num;
} Line;

Line lines[MAX_NUM_LINES];
int num_lines = 0;

void add_line(char* text) {
    if (num_lines >= MAX_NUM_LINES) {
        printf("Error: Maximum number of lines reached.\n");
        return;
    }
    strcpy(lines[num_lines].text, text);
    lines[num_lines].line_num = num_lines + 1;
    num_lines++;
}

void print_line(int line_num) {
    if (line_num < 1 || line_num > num_lines) {
        printf("Error: Invalid line number.\n");
        return;
    }
    printf("%d: %s\n", line_num, lines[line_num - 1].text);
}

void delete_line(int line_num) {
    if (line_num < 1 || line_num > num_lines) {
        printf("Error: Invalid line number.\n");
        return;
    }
    for (int i = line_num - 1; i < num_lines - 1; i++) {
        strcpy(lines[i].text, lines[i + 1].text);
        lines[i].line_num = i + 1;
    }
    num_lines--;
}

void save_to_file(char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    for (int i = 0; i < num_lines; i++) {
        fprintf(f, "%d: %s\n", lines[i].line_num, lines[i].text);
    }
    fclose(f);
}

void load_from_file(char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error: Could not open file for reading.\n");
        return;
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, f)!= NULL) {
        int line_num = atoi(line);
        char* text = strchr(line, ':') + 1;
        add_line(text);
    }
    fclose(f);
}

int main() {
    add_line("Hello, world!");
    add_line("This is a test.");
    print_line(2);
    delete_line(2);
    print_line(2);
    save_to_file("example.txt");
    load_from_file("example.txt");
    print_line(1);
    return 0;
}