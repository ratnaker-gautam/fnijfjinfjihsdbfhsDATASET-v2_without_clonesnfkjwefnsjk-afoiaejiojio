//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_LINE_SIZE 80
#define MAX_WORD_SIZE 20

// Function to calculate checksum
int checksum(char *filename) {
    FILE *file;
    char ch;
    int sum = 0;
    
    // Open the file for reading
    file = fopen(filename, "r");
    
    // Check if file was opened successfully
    if (file == NULL) {
        printf("Error: File %s not found\n", filename);
        exit(1);
    }
    
    // Read each character from the file
    while ((ch = fgetc(file))!= EOF) {
        // Convert to uppercase
        ch = toupper(ch);
        // Add to checksum
        sum += ch;
    }
    
    // Close the file
    fclose(file);
    
    // Return the checksum
    return sum;
}

// Function to read a line from the file
void read_line(char *line, FILE *file) {
    char ch;
    int i = 0;
    
    // Read each character from the line
    while ((ch = fgetc(file))!= EOF && ch!= '\n' && i < MAX_LINE_SIZE) {
        // Convert to uppercase
        ch = toupper(ch);
        // Add to line
        line[i++] = ch;
    }
    
    // Add null terminator
    line[i] = '\0';
}

// Function to read a word from the line
void read_word(char *word, char *line) {
    int i = 0;
    
    // Find the start of the word
    while (isspace(line[i])) {
        i++;
    }
    
    // Copy the word to the buffer
    strncpy(word, line + i, MAX_WORD_SIZE);
}

// Function to print the usage of the program
void print_usage(char *program_name) {
    printf("Usage: %s filename\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        print_usage(argv[0]);
        exit(1);
    }
    
    // Calculate checksum
    int checksum_value = checksum(argv[1]);
    
    // Print the checksum
    printf("Checksum of %s is %d\n", argv[1], checksum_value);
    
    return 0;
}