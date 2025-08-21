//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    int value;
    char name[20];
} MedievalBucketElement;

void medieval_bucket_sort(MedievalBucketElement* elements, int num_elements, int bucket_size) {
    int i, j, index;
    MedievalBucketElement* bucket[10];

    for (i = 0; i < 10; i++) {
        bucket[i] = malloc(bucket_size * sizeof(MedievalBucketElement));
    }

    for (i = 0; i < num_elements; i++) {
        index = (elements[i].value % 10);
        bucket[index]->value = elements[i].value;
        strcpy(bucket[index]->name, elements[i].name);
    }

    for (i = 0; i < 10; i++) {
        int current_bucket_size = 0;

        printf("\nThe contents of bucket %d:\n", i);

        for (j = 0; j < bucket_size && j < current_bucket_size + bucket_size; j++) {
            if (bucket[i] != NULL) {
                printf("| %s (%d) |", bucket[i]->name, bucket[i]->value);
                current_bucket_size++;
                i++; // move to next empty slot in the bucket array

                if (i >= 10) {
                    i = 0;
                }
            } else {
                printf("| Empty |");
            }
        }

        printf("\n");

        for (j = 0; j < bucket_size; j++) {
            int next_bucket_index = (bucket[i]->value / 10) % 10;

            if (next_bucket_index != i) {
                MedievalBucketElement temp = *bucket[i];
                bucket[i] = bucket[next_bucket_index];
                bucket[next_bucket_index] = &temp;
            }
        }
    }

    for (i = 0, j = 0; i < num_elements; i++) {
        index = (elements[i].value % 10);

        elements[i] = bucket[index][j++];
    }

    for (i = 0; i < 10; i++) {
        free(bucket[i]);
    }
}

int main() {
    int num_elements = 15;
    int bucket_size = 5;

    MedievalBucketElement medieval_elements[num_elements];

    for (int i = 0; i < num_elements; i++) {
        medieval_elements[i].value = rand() % 50;
        sprintf(medieval_elements[i].name, "Knight %d", i + 1);
    }

    medieval_bucket_sort(medieval_elements, num_elements, bucket_size);

    for (int i = 0; i < num_elements; i++) {
        printf("| %s (%d) |", medieval_elements[i].name, medieval_elements[i].value);
    }

    return 0;
}