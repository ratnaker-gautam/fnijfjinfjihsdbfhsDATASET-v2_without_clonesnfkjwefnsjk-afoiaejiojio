//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

// Define the structure for the thread data
typedef struct {
    char *text;
    int text_len;
    int num_sentences;
    int *sentence_lengths;
    char **sentences;
} thread_data;

// Define the function to be executed by each thread
void *summarize_text(void *arg) {
    // Get the thread data
    thread_data *data = (thread_data *)arg;

    // Split the text into sentences
    data->sentences = malloc(data->num_sentences * sizeof(char *));
    int start = 0;
    int end = 0;
    int sentence_index = 0;
    while (end < data->text_len) {
        if (data->text[end] == '.' || data->text[end] == '!' || data->text[end] == '?') {
            data->sentences[sentence_index] = malloc((end - start + 1) * sizeof(char));
            strncpy(data->sentences[sentence_index], data->text + start, end - start);
            data->sentences[sentence_index][end - start] = '\0';
            data->sentence_lengths[sentence_index] = end - start + 1;
            sentence_index++;
            start = end + 1;
        }
        end++;
    }

    // Sort the sentences by length
    for (int i = 0; i < data->num_sentences - 1; i++) {
        for (int j = 0; j < data->num_sentences - i - 1; j++) {
            if (data->sentence_lengths[j] < data->sentence_lengths[j + 1]) {
                int temp = data->sentence_lengths[j];
                data->sentence_lengths[j] = data->sentence_lengths[j + 1];
                data->sentence_lengths[j + 1] = temp;
                char *temp_ptr = data->sentences[j];
                data->sentences[j] = data->sentences[j + 1];
                data->sentences[j + 1] = temp_ptr;
            }
        }
    }

    // Create the summary
    int summary_len = 0;
    for (int i = 0; i < data->num_sentences; i++) {
        summary_len += data->sentence_lengths[i];
    }
    char *summary = malloc(summary_len + 1);
    strcpy(summary, data->sentences[0]);
    for (int i = 1; i < data->num_sentences; i++) {
        strcat(summary, " ");
        strcat(summary, data->sentences[i]);
    }

    // Return the summary
    return summary;
}

int main() {
    // Get the text to be summarized
    char *text = "This is a long text that needs to be summarized. It has multiple sentences and some punctuation. The goal is to extract the most important sentences and create a concise summary.";
    int text_len = strlen(text);

    // Create the thread data
    thread_data data;
    data.text = text;
    data.text_len = text_len;
    data.num_sentences = 0;
    for (int i = 0; i < text_len; i++) {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?') {
            data.num_sentences++;
        }
    }
    data.sentence_lengths = malloc(data.num_sentences * sizeof(int));
    data.sentences = NULL;

    // Create the thread
    pthread_t thread;
    pthread_create(&thread, NULL, summarize_text, &data);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Get the summary from the thread data
    char *summary = data.sentences[0];

    // Print the summary
    printf("Summary: %s\n", summary);

    // Free the memory allocated by the thread
    free(summary);
    for (int i = 0; i < data.num_sentences; i++) {
        free(data.sentences[i]);
    }
    free(data.sentences);
    free(data.sentence_lengths);

    return 0;
}