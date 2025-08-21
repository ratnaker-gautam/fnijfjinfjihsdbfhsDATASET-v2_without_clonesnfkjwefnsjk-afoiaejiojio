//GEMINI-pro DATASET v1.0 Category: Educational ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 4096
#define PAGE_COUNT 1024

typedef struct {
    void *base;
    size_t size;
    int ref_count;
} page_t;

typedef struct {
    page_t *pages[PAGE_COUNT];
    size_t page_count;
} memory_manager_t;

memory_manager_t *memory_manager_init() {
    memory_manager_t *mm = malloc(sizeof(memory_manager_t));
    if (!mm) {
        return NULL;
    }
    memset(mm->pages, 0, sizeof(mm->pages));
    mm->page_count = 0;
    return mm;
}

void memory_manager_destroy(memory_manager_t *mm) {
    for (size_t i = 0; i < mm->page_count; i++) {
        free(mm->pages[i]->base);
        free(mm->pages[i]);
    }
    free(mm);
}

void *memory_manager_alloc(memory_manager_t *mm, size_t size) {
    if (size > PAGE_SIZE) {
        return NULL;
    }

    for (size_t i = 0; i < mm->page_count; i++) {
        if (mm->pages[i]->size >= size && mm->pages[i]->ref_count == 0) {
            mm->pages[i]->ref_count++;
            return mm->pages[i]->base;
        }
    }

    page_t *page = malloc(sizeof(page_t));
    if (!page) {
        return NULL;
    }
    page->base = malloc(PAGE_SIZE);
    if (!page->base) {
        free(page);
        return NULL;
    }
    page->size = PAGE_SIZE;
    page->ref_count = 1;

    mm->pages[mm->page_count++] = page;
    return page->base;
}

void memory_manager_free(memory_manager_t *mm, void *ptr) {
    for (size_t i = 0; i < mm->page_count; i++) {
        if (mm->pages[i]->base == ptr) {
            mm->pages[i]->ref_count--;
            if (mm->pages[i]->ref_count == 0) {
                free(mm->pages[i]->base);
                free(mm->pages[i]);
                mm->pages[i] = NULL;
                mm->page_count--;
            }
            return;
        }
    }
}

int main() {
    memory_manager_t *mm = memory_manager_init();
    if (!mm) {
        return 1;
    }

    char *str = memory_manager_alloc(mm, 100);
    if (!str) {
        goto cleanup;
    }
    strcpy(str, "Hello, world!");

    printf("%s\n", str);

    memory_manager_free(mm, str);

cleanup:
    memory_manager_destroy(mm);
    return 0;
}