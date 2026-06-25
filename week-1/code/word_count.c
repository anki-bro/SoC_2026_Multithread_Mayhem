#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <ctype.h>

char *buffer;
long total_words = 0;

typedef struct {
    long start;
    long end;
} thread_arg_t;

void *count_words(void *arg) {

    thread_arg_t *t = (thread_arg_t *)arg;

    long start = t->start;

    if (start != 0 &&
        !isspace(buffer[start]) &&
        !isspace(buffer[start - 1])) {

        while (start < t->end &&
               !isspace(buffer[start])) {
            start++;
        }
    }

    long local = 0;
    int in_word = 0;

    for (long i = start; i < t->end; i++) {

        if (!isspace(buffer[i])) {

            if (!in_word) {
                local++;
                in_word = 1;
            }

        } else {
            in_word = 0;
        }
    }

    total_words += local;

    return NULL;
}

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Usage: %s <file> <threads>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (!fp) {
        perror("fopen");
        return 1;
    }

    int num_threads = atoi(argv[2]);

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);

    buffer = malloc(size + 1);

    fread(buffer, 1, size, fp);
    buffer[size] = '\0';

    fclose(fp);

    pthread_t threads[num_threads];
    thread_arg_t args[num_threads];

    long chunk = size / num_threads;

    for (int i = 0; i < num_threads; i++) {

        args[i].start = i * chunk;

        args[i].end =
            (i == num_threads - 1)
            ? size
            : (i + 1) * chunk;

        pthread_create(&threads[i],
                       NULL,
                       count_words,
                       &args[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Word count: %ld\n", total_words);

    free(buffer);

    return 0;
}