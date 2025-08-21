//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Mutex to protect the shared data
pthread_mutex_t mutex;

// Condition variable to signal when new data is available
pthread_cond_t cond;

// Shared data structure
struct book {
  char *title;
  char *author;
  int num_pages;
};

// Thread function to read a book
void *read_book(void *arg) {
  struct book *book = (struct book *)arg;

  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Wait until the book is available
  while (book->title == NULL || book->author == NULL || book->num_pages == 0) {
    pthread_cond_wait(&cond, &mutex);
  }

  // Read the book
  printf("Reading book: %s by %s (%d pages)\n", book->title, book->author, book->num_pages);

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  return NULL;
}

// Thread function to load a book
void *load_book(void *arg) {
  struct book *book = (struct book *)arg;

  // Load the book from a file or database
  book->title = "The Catcher in the Rye";
  book->author = "J.D. Salinger";
  book->num_pages = 277;

  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Signal that the book is now available
  pthread_cond_signal(&cond);

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the book struct
  struct book book;

  // Create the threads
  pthread_t read_thread, load_thread;
  pthread_create(&read_thread, NULL, read_book, &book);
  pthread_create(&load_thread, NULL, load_book, &book);

  // Join the threads
  pthread_join(read_thread, NULL);
  pthread_join(load_thread, NULL);

  // Cleanup
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}