#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

int *buffer;
int capacity;

int count = 0;
int in = 0;
int out = 0;

pthread_mutex_t buffer_lock;
pthread_cond_t not_full;
pthread_cond_t not_empty;

void buffer_init(int cap)
{
    capacity = cap;
    buffer = malloc(capacity * sizeof(int));

    count = 0;
    in = 0;
    out = 0;

    pthread_mutex_init(&buffer_lock, NULL);
    pthread_cond_init(&not_full, NULL);
    pthread_cond_init(&not_empty, NULL);
}

void buffer_put(int item)
{
    pthread_mutex_lock(&buffer_lock);

    while (count == capacity){
        pthread_cond_wait(&not_full, &buffer_lock);
    }

    buffer[in] = item;
    in = (in + 1) % capacity;
    count++;

    pthread_cond_broadcast(&not_empty);

    pthread_mutex_unlock(&buffer_lock);
}

int buffer_get(void)
{
    pthread_mutex_lock(&buffer_lock);

    while (count == 0){
        pthread_cond_wait(&not_empty, &buffer_lock);
    }

    int item = buffer[out];

    out = (out + 1) % capacity;
    count--;

    pthread_cond_broadcast(&not_full);

    pthread_mutex_unlock(&buffer_lock);

    return item;
}

void buffer_destroy(void)
{
    free(buffer);

    pthread_mutex_destroy(&buffer_lock);
    pthread_cond_destroy(&not_full);
    pthread_cond_destroy(&not_empty);
}

#define BUFFER_SIZE 1

#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 2

#define ITEMS_PER_PRODUCER 1000
#define TOTAL_ITEMS (NUM_PRODUCERS * ITEMS_PER_PRODUCER)

long long produced_sum = 0;
long long consumed_sum = 0;
pthread_mutex_t sum_lock;

void *producer(void *arg)
{
    long id = (long)arg;

    for (int i = 0; i < ITEMS_PER_PRODUCER; i++) {

        int item = id * 1000 + i;

        pthread_mutex_lock(&sum_lock);
        produced_sum += item;
        pthread_mutex_unlock(&sum_lock);

        buffer_put(item);
    }

    return NULL;
}

void *consumer(void *arg)
{
    long items_to_consume = (long)arg;

    for (long i = 0; i < items_to_consume; i++) {

        int item = buffer_get();

        pthread_mutex_lock(&sum_lock);
        consumed_sum += item;
        pthread_mutex_unlock(&sum_lock);
    }

    return NULL;
}

int main(void)
{
    pthread_t producers[NUM_PRODUCERS];
    pthread_t consumers[NUM_CONSUMERS];

    buffer_init(BUFFER_SIZE);
    pthread_mutex_init(&sum_lock, NULL);

    for (long i = 0; i < NUM_PRODUCERS; i++){
        pthread_create(&producers[i], NULL, producer, (void *)i);
    }

    pthread_create(&consumers[0], NULL, consumer, (void *)(TOTAL_ITEMS / 2));

    pthread_create(&consumers[1], NULL,consumer,(void *)(TOTAL_ITEMS - TOTAL_ITEMS / 2));

    for (int i = 0; i < NUM_PRODUCERS; i++)
        pthread_join(producers[i], NULL);

    for (int i = 0; i < NUM_CONSUMERS; i++)
        pthread_join(consumers[i], NULL);

    printf("Produced items : %d\n", TOTAL_ITEMS);
    printf("Consumed items : %d\n", TOTAL_ITEMS);

    printf("Produced sum   : %lld\n", produced_sum);
    printf("Consumed sum   : %lld\n", consumed_sum);

    if (produced_sum == consumed_sum)
        printf("SUCCESS\n");
    else
        printf("FAIL\n");

    buffer_destroy();
    pthread_mutex_destroy(&sum_lock);

    return 0;
}