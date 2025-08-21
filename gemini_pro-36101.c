//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct node {
    char* term;
    int count;
    struct node*  next;
} node_t;

typedef struct {
    node_t* head;
    int size;
    int num_spam;
} spam_filter_t;

spam_filter_t filter;

void init_filter()
{
    filter.head = NULL;
    filter.size = 0;
    filter.num_spam = 0;
}

void train_filter(const char* text, int is_spam)
{
    char* token = strtok(text, " ");
    while (token != NULL)
    {
        //convert to lower case
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        node_t* new_node = (node_t*)malloc(sizeof(node_t));
        new_node->term = strdup(token);
        new_node->count = 1;
        new_node->next = NULL;

        //add to the beginning of the list
        new_node->next = filter.head;
        filter.head = new_node;
        filter.size++;

        if (is_spam)
        {
            filter.num_spam++;
        }

        token = strtok(NULL, " "); //get the next token
    }
}

double get_spam_prob(const char* text)
{
    char* token = strtok(text, " ");
    double spam_prob = 0.0;
    while (token != NULL)
    {
        //convert to lower case
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        node_t* current = filter.head;
        while (current != NULL)
        {
            if (strcmp(current->term, token) == 0)
            {
                spam_prob += current->count / (double)filter.size;
            }
            current = current->next;
        }

        token = strtok(NULL, " "); //get the next token
    }

    //apply bayes rule
    spam_prob = spam_prob * ((double)filter.num_spam / (double)filter.size) /
                (((double)filter.num_spam / (double)filter.size) + ((double)(filter.size -
                                                                        filter.num_spam) / (double)filter.size));
    return spam_prob;
}

int is_spam(const char* text)
{
    double prob = get_spam_prob(text);
    return prob >= 0.5;
}

int main()
{
    init_filter();

    //train the filter with some spam and non-spam emails
    train_filter("viagra free!!!", 1);
    train_filter("meet singles in your area", 1);
    train_filter("make money fast", 1);

    train_filter("hello world", 0);
    train_filter("how are you?", 0);
    train_filter("what's up?", 0);

    //check if some new emails are spam or not
    printf("%s: %d\n", "this is a spam email", is_spam("this is a spam email"));
    printf("%s: %d\n", "this is not a spam email", is_spam("this is not a spam email"));

    return 0;
}