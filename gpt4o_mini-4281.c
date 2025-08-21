//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000
#define CHUNK_SIZE 1024
#define DELIMITERS " \n\t.,;:!?"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void count_words(const char *text, WordCount *word_counts, int *word_count) {
    char *token, *text_copy;
    int found = 0;

    text_copy = strdup(text);
    token = strtok(text_copy, DELIMITERS);

    while (token != NULL) {
        to_lowercase(token);
        found = 0;

        for (int i = 0; i < *word_count; i++) {
            if (strcmp(word_counts[i].word, token) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }

        if (!found && *word_count < MAX_WORDS) {
            strcpy(word_counts[*word_count].word, token);
            word_counts[*word_count].count = 1;
            (*word_count)++;
        }

        token = strtok(NULL, DELIMITERS);
    }

    free(text_copy);
}

void merge_word_counts(WordCount *global_counts, int *global_count, WordCount *local_counts, int local_count) {
    for (int i = 0; i < local_count; i++) {
        int found = 0;
        for (int j = 0; j < *global_count; j++) {
            if (strcmp(global_counts[j].word, local_counts[i].word) == 0) {
                global_counts[j].count += local_counts[i].count;
                found = 1;
                break;
            }
        }

        if (!found && *global_count < MAX_WORDS) {
            strcpy(global_counts[*global_count].word, local_counts[i].word);
            global_counts[*global_count].count = local_counts[i].count;
            (*global_count)++;
        }
    }
}

void distribute_work(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char chunk[CHUNK_SIZE];
    pid_t pids[10]; // Assuming a maximum of 10 processes
    int num_processes = 0;

    while (fgets(chunk, CHUNK_SIZE, file)) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("Fork failed");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0) { // Child process
            WordCount local_counts[MAX_WORDS] = {0};
            int local_count = 0;

            count_words(chunk, local_counts, &local_count);

            // Write results to a temporary file
            char temp_filename[20];
            sprintf(temp_filename, "temp_%d.txt", getpid());
            FILE *temp_file = fopen(temp_filename, "w");
            for (int i = 0; i < local_count; i++) {
                fprintf(temp_file, "%s %d\n", local_counts[i].word, local_counts[i].count);
            }
            fclose(temp_file);
            exit(EXIT_SUCCESS);
        }
        else {
            pids[num_processes++] = pid;
        }
    }

    fclose(file);

    // Wait for all child processes to finish
    for (int i = 0; i < num_processes; i++) {
        waitpid(pids[i], NULL, 0);
    }

    // Collecting results
    WordCount global_counts[MAX_WORDS] = {0};
    int global_count = 0;

    for (int i = 0; i < num_processes; i++) {
        char temp_filename[20];
        sprintf(temp_filename, "temp_%d.txt", pids[i]);
        FILE *temp_file = fopen(temp_filename, "r");
        if (!temp_file) {
            perror("Error opening temp file");
            continue;
        }

        WordCount local_counts[MAX_WORDS] = {0};
        int local_count = 0;

        while (fscanf(temp_file, "%s %d", local_counts[local_count].word, &local_counts[local_count].count) != EOF) {
            local_count++;
        }

        merge_word_counts(global_counts, &global_count, local_counts, local_count);
        fclose(temp_file);
        remove(temp_filename); // Clean up temporary file
    }

    // Output final word counts
    printf("Word Frequency Count:\n");
    for (int i = 0; i < global_count; i++) {
        printf("%s: %d\n", global_counts[i].word, global_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    distribute_work(argv[1]);

    return EXIT_SUCCESS;
}