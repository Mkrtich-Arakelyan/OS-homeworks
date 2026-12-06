#define _DEFAULT_SOURCE
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define K 3
#define N 9

sem_t printers;
pthread_mutex_t count_mutex;
int printing = 0;
int peak = 0;

void *print_job(void *arg)
{
    int id = *(int *)arg;

    while (sem_wait(&printers) == -1) {
        if (errno != EINTR) {
            perror("sem_wait");
            exit(1);
        }
    }

    pthread_mutex_lock(&count_mutex);
    printing++;
    if (printing > peak)
        peak = printing;
    printf("Thread %d is printing (%d/%d printers in use)\n",
           id, printing, K);
    pthread_mutex_unlock(&count_mutex);

    usleep(100000);

    pthread_mutex_lock(&count_mutex);
    printing--;
    printf("Thread %d finished (%d/%d printers in use)\n",
           id, printing, K);
    pthread_mutex_unlock(&count_mutex);

    if (sem_post(&printers) == -1) {
        perror("sem_post");
        exit(1);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[N];
    int ids[N];

    if (sem_init(&printers, 0, K) == -1) {
        perror("sem_init");
        return 1;
    }

    if (pthread_mutex_init(&count_mutex, NULL) != 0) {
        fprintf(stderr, "Could not initialize mutex\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, print_job, &ids[i]) != 0) {
            fprintf(stderr, "Could not create thread\n");
            return 1;
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Could not join thread\n");
            return 1;
        }
    }

    printf("Peak simultaneous print jobs: %d (limit %d)\n", peak, K);

    pthread_mutex_destroy(&count_mutex);
    sem_destroy(&printers);
    return 0;
}
