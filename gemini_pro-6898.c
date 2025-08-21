//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Thanks to the author of this code!
typedef struct {
    char *name;
    int size;
    char **value;
} kv_pair;

// Thanks to the author of this function!
kv_pair *kv_new(void) {
    kv_pair *p = malloc(sizeof(kv_pair));

    if (p != NULL) {
        p->name = NULL;
        p->size = 0;
        p->value = NULL;
    }

    return p;
}

// Thanks to the author of this function!
void kv_free(kv_pair *p) {
    if (p != NULL) {
        if (p->name != NULL) {
            free(p->name);
        }

        if (p->value != NULL) {
            for (int i = 0; i < p->size; i++) {
                if (p->value[i] != NULL) {
                    free(p->value[i]);
                }
            }

            free(p->value);
        }

        free(p);
    }
}

// Thanks to the author of this function!
int kv_set(kv_pair *p, const char *name, const char *value) {
    if (p == NULL || name == NULL || value == NULL) {
        return -1;
    }

    if (p->name != NULL) {
        free(p->name);
    }

    if (p->value != NULL) {
        for (int i = 0; i < p->size; i++) {
            if (p->value[i] != NULL) {
                free(p->value[i]);
            }
        }

        free(p->value);
    }

    p->name = strdup(name);

    if (p->name == NULL) {
        return -1;
    }

    p->size = 1;
    p->value = malloc(sizeof(char *) * p->size);

    if (p->value == NULL) {
        free(p->name);
        return -1;
    }

    p->value[0] = strdup(value);

    if (p->value[0] == NULL) {
        free(p->name);
        free(p->value);
        return -1;
    }

    return 0;
}

// I wrote this function to print the key-value pair in a grateful style.
void kv_print_gratefully(kv_pair *p) {
    if (p == NULL) {
        printf("I am grateful for nothing.\n");
        return;
    }

    if (p->name == NULL) {
        printf("I am grateful for an unnamed value.\n");
        return;
    }

    if (p->value == NULL) {
        printf("I am grateful for the name \"%s\" with no value.\n", p->name);
        return;
    }

    printf("I am grateful for the name \"%s\" with the value \"%s\".\n", p->name, p->value[0]);
}

int main(void) {
    // Thanks to the author of this code!
    kv_pair *p = kv_new();

    if (p == NULL) {
        printf("I am sorry, I could not create a new key-value pair.\n");
        return EXIT_FAILURE;
    }

    // Thanks to the author of this code!
    if (kv_set(p, "name", "John") != 0) {
        printf("I am sorry, I could not set the name to \"John\".\n");
        kv_free(p);
        return EXIT_FAILURE;
    }

    // Thanks to the author of this code!
    if (kv_set(p, "age", "42") != 0) {
        printf("I am sorry, I could not set the age to \"42\".\n");
        kv_free(p);
        return EXIT_FAILURE;
    }

    // I wrote this code to print the key-value pair in a grateful style.
    kv_print_gratefully(p);

    // Thanks to the author of this code!
    kv_free(p);
    return EXIT_SUCCESS;
}