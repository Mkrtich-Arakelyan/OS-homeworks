#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 8
#define P 2
#define C 2
#define K 6

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t buffer_mutex;

void wait_for_slot(sem_t *slots)
{
    while (sem_wait(slots) == -1) {
        if (errno != EINTR) {
            perror("sem_wait");
            exit(1);
        }
    }
}

void *producer(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < K; i++) {
        int item = id * K + i + 1;

        wait_for_slot(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);

        buffer[in_pos] = item;
        in_pos = (in_pos + 1) % BUFFER_SIZE;
        printf("Producer %d produced %d\n", id + 1, item);

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
    }

    return NULL;
}

void *consumer(void *arg)
{
    int id = *(int *)arg;

    for (int i = id; i < P * K; i += C) {
        wait_for_slot(&full_slots);
        pthread_mutex_lock(&buffer_mutex);

        int item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;
        printf("Consumer %d consumed %d\n", id + 1, item);

        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
    }

    return NULL;
}

int main(void)
{
    pthread_t producers[P], consumers[C];
    int producer_ids[P], consumer_ids[C];

    if (sem_init(&empty_slots, 0, BUFFER_SIZE) == -1 ||
        sem_init(&full_slots, 0, 0) == -1 ||
        pthread_mutex_init(&buffer_mutex, NULL) != 0) {
        fprintf(stderr, "Could not initialize synchronization\n");
        return 1;
    }

    for (int i = 0; i < P; i++) {
        producer_ids[i] = i;
        if (pthread_create(&producers[i], NULL, producer, &producer_ids[i]) != 0) {
            fprintf(stderr, "Could not create producer\n");
            return 1;
        }
    }

    for (int i = 0; i < C; i++) {
        consumer_ids[i] = i;
        if (pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]) != 0) {
            fprintf(stderr, "Could not create consumer\n");
            return 1;
        }
    }

    for (int i = 0; i < P; i++) {
        if (pthread_join(producers[i], NULL) != 0)
            return 1;
    }

    for (int i = 0; i < C; i++) {
        if (pthread_join(consumers[i], NULL) != 0)
            return 1;
    }

    printf("Finished: %d items produced and consumed\n", P * K);

    pthread_mutex_destroy(&buffer_mutex);
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    return 0;
}
