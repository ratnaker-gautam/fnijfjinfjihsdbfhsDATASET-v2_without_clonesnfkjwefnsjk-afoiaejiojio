//Falcon2-11B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_READ_LENGTH 1000
#define MAX_GENOME_LENGTH 1000000

typedef struct {
    int start;
    int length;
    char sequence[MAX_READ_LENGTH];
} Read;

typedef struct {
    int id;
    int start;
    int length;
    char sequence[MAX_GENOME_LENGTH];
} Contig;

int main() {
    Read reads[1000];
    Contig contigs[1000];
    int num_reads = 0, num_contigs = 0;

    printf("Enter the number of reads: ");
    scanf("%d", &num_reads);

    printf("Enter the number of contigs: ");
    scanf("%d", &num_contigs);

    for (int i = 0; i < num_reads; i++) {
        printf("Enter read %d's sequence: ", i + 1);
        fgets(reads[i].sequence, MAX_READ_LENGTH, stdin);
        reads[i].length = strlen(reads[i].sequence);
        reads[i].start = 0;
        num_reads++;
    }

    for (int i = 0; i < num_contigs; i++) {
        printf("Enter contig %d's sequence: ", i + 1);
        fgets(contigs[i].sequence, MAX_GENOME_LENGTH, stdin);
        contigs[i].length = strlen(contigs[i].sequence);
        contigs[i].start = 0;
        num_contigs++;
    }

    int matched = 0;
    int mismatch = 0;
    int gap = 0;
    int gap_len = 0;

    for (int i = 0; i < num_reads; i++) {
        for (int j = 0; j < num_contigs; j++) {
            int match_len = 0;
            int match_start = 0;

            for (int k = 0; k < reads[i].length; k++) {
                if (contigs[j].sequence[k] == reads[i].sequence[k]) {
                    match_len++;
                    match_start = k;
                } else {
                    break;
                }
            }

            if (match_len > 0) {
                if (contigs[j].start + match_len <= MAX_GENOME_LENGTH) {
                    int max_match = 0;
                    int max_start = 0;

                    for (int k = 0; k < num_contigs; k++) {
                        if (contigs[k].start + contigs[k].length - match_len > 0) {
                            int match_len2 = 0;
                            int match_start2 = 0;

                            for (int m = 0; m < match_len; m++) {
                                if (contigs[k].sequence[match_start2 + m] == contigs[j].sequence[match_start + m]) {
                                    match_len2++;
                                    match_start2 = match_start + m;
                                } else {
                                    break;
                                }
                            }

                            if (match_len2 > max_match) {
                                max_match = match_len2;
                                max_start = match_start2;
                            }
                        }
                    }

                    if (max_match > 0) {
                        int insert_len = contigs[j].length - max_match;
                        contigs[j].length += insert_len;
                        contigs[j].sequence[contigs[j].length - insert_len] = '-';
                        contigs[j].start += max_match;
                        num_contigs--;
                        gap += insert_len;
                        gap_len += insert_len;
                    } else {
                        int insert_len = reads[i].length - match_len;
                        reads[i].length += insert_len;
                        reads[i].sequence[reads[i].length - insert_len] = '-';
                        num_reads--;
                        gap += insert_len;
                        gap_len += insert_len;
                    }

                    matched++;
                }
            }
        }
    }

    printf("Number of reads: %d\n", num_reads);
    printf("Number of contigs: %d\n", num_contigs);
    printf("Number of matched reads: %d\n", matched);
    printf("Number of mismatches: %d\n", mismatch);
    printf("Number of gaps: %d\n", gap);
    printf("Total length of gaps: %d\n", gap_len);

    return 0;
}