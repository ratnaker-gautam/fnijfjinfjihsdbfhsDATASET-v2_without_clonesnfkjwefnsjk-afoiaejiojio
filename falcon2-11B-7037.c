//Falcon2-11B DATASET v1.0 Category: Word Count Tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Define a structure to hold the thread's data
typedef struct {
    char *file_path;
    char *output_file;
    int num_lines;
    int num_words;
} thread_data;

// Function to read and count words in a file
void* word_count(void* data) {
    thread_data *td = (thread_data*)data;
    FILE *fp = fopen(td->file_path, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }
    char line[256];
    int line_count = 0;
    int word_count = 0;
    while (fgets(line, sizeof(line), fp)) {
        line_count++;
        char *word;
        word = strtok(line, " ");
        while (word!= NULL) {
            word_count++;
            word = strtok(NULL, " ");
        }
    }
    fclose(fp);
    td->num_lines = line_count;
    td->num_words = word_count;
    // Write the result to the output file
    FILE *fp2 = fopen(td->output_file, "w");
    fprintf(fp2, "Number of lines: %d\n", td->num_lines);
    fprintf(fp2, "Number of words: %d\n", td->num_words);
    fclose(fp2);
    return NULL;
}

// Main function
int main(int argc, char **argv) {
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }
    thread_data td;
    td.file_path = argv[1];
    td.output_file = argv[2];
    td.num_lines = 0;
    td.num_words = 0;
    pthread_t tid[2];
    pthread_create(&tid[0], NULL, word_count, &td);
    pthread_create(&tid[1], NULL, word_count, &td);
    pthread_join(tid[0], NULL);
    pthread_join(tid[1], NULL);
    printf("Number of lines: %d\n", td.num_lines);
    printf("Number of words: %d\n", td.num_words);
    return 0;
}