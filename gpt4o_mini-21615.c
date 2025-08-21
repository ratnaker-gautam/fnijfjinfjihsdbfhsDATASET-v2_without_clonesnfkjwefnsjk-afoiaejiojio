//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Structure to hold word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function to normalize and get words from the text
int get_words(FILE *file, char words[][MAX_WORD_LENGTH], int max_words) {
    char buffer[1024];
    int count = 0;

    while (fgets(buffer, sizeof(buffer), file) && count < max_words) {
        char *token = strtok(buffer, " \n");
        while (token != NULL && count < max_words) {
            // Normalize words to lower case
            for (char *p = token; *p; ++p) {
                *p = tolower(*p);
            }
            strcpy(words[count], token);
            count++;
            token = strtok(NULL, " \n");
        }
    }
    return count;
}

// Function to count the frequency of words in a chunk
void count_word_frequency(char words[][MAX_WORD_LENGTH], int start, int end, int write_fd) {
    WordCount wc[MAX_WORDS] = {0};
    int wc_count = 0;

    for (int i = start; i < end; i++) {
        int found = 0;
        for (int j = 0; j < wc_count; j++) {
            if (strcmp(wc[j].word, words[i]) == 0) {
                wc[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(wc[wc_count].word, words[i]);
            wc[wc_count].count = 1;
            wc_count++;
        }
    }
    
    // Send results to parent process
    write(write_fd, wc, sizeof(WordCount) * wc_count);
    close(write_fd);
}

// Function to merge word counts from various processes
void merge_word_counts(WordCount *final_wc, int *final_count, WordCount *wc, int count) {
    for (int i = 0; i < count; i++) {
        int found = 0;
        for (int j = 0; j < *final_count; j++) {
            if (strcmp(final_wc[j].word, wc[i].word) == 0) {
                final_wc[j].count += wc[i].count;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(final_wc[*final_count].word, wc[i].word);
            final_wc[*final_count].count = wc[i].count;
            (*final_count)++;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load words from the file
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("File opening failed");
        return EXIT_FAILURE;
    }
    
    int total_words = get_words(file, words, MAX_WORDS);
    fclose(file);

    // Set up distributed processes
    int num_processes = 4; // Number of subprocesses
    int pipe_fds[num_processes][2]; // Pipe file descriptors
    for (int i = 0; i < num_processes; i++) {
        if (pipe(pipe_fds[i]) == -1) {
            perror("Pipe creation failed");
            return EXIT_FAILURE;
        }
    }
    
    // Create child processes
    for (int i = 0; i < num_processes; i++) {
        pid_t pid = fork();
        if (pid == 0) { // Child process
            close(pipe_fds[i][0]); // Close read end
            int chunk_size = total_words / num_processes;
            int start_index = i * chunk_size;
            int end_index = (i == num_processes - 1) ? total_words : start_index + chunk_size;
            count_word_frequency(words, start_index, end_index, pipe_fds[i][1]);
            exit(EXIT_SUCCESS); // Exit child process
        } else if (pid < 0) {
            perror("Fork failed");
            return EXIT_FAILURE;
        }
        close(pipe_fds[i][1]); // Close write end in parent process
    }

    // Collect results from children
    WordCount final_wc[MAX_WORDS] = {0};
    int final_count = 0;

    for (int i = 0; i < num_processes; i++) {
        WordCount wc[MAX_WORDS];
        int wc_size;
        read(pipe_fds[i][0], wc, sizeof(WordCount) * MAX_WORDS);
        for (wc_size = 0; wc[wc_size].count > 0 && wc_size < MAX_WORDS; wc_size++);
        merge_word_counts(final_wc, &final_count, wc, wc_size);
    }

    // Wait for all child processes to complete
    for (int i = 0; i < num_processes; i++) {
        wait(NULL);
    }

    // Print results
    printf("Word Frequency:\n");
    for (int i = 0; i < final_count; i++) {
        printf("%s: %d\n", final_wc[i].word, final_wc[i].count);
    }

    return EXIT_SUCCESS;
}