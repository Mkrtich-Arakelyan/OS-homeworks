#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define N 5

sem_t semA, semB, semC;

void print_turns(char letter, sem_t *own, sem_t *next)
{
    for (int i = 0; i < N; i++) {
        while (sem_wait(own) == -1) {
            if (errno != EINTR) {
                perror("sem_wait");
                exit(1);
            }
        }

        printf("%c %d\n", letter, i);

        if (sem_post(next) == -1) {
            perror("sem_post");
            exit(1);
        }
    }
}

void *thread_A(void *arg)
{
    (void)arg;
    print_turns('A', &semA, &semB);
    return NULL;
}

void *thread_B(void *arg)
{
    (void)arg;
    print_turns('B', &semB, &semC);
    return NULL;
}

void *thread_C(void *arg)
{
    (void)arg;
    print_turns('C', &semC, &semA);
    return NULL;
}

int main(void)
{
    pthread_t a, b, c;

    if (sem_init(&semA, 0, 1) == -1 ||
        sem_init(&semB, 0, 0) == -1 ||
        sem_init(&semC, 0, 0) == -1) {
        perror("sem_init");
        return 1;
    }

    if (pthread_create(&a, NULL, thread_A, NULL) != 0 ||
        pthread_create(&b, NULL, thread_B, NULL) != 0 ||
        pthread_create(&c, NULL, thread_C, NULL) != 0) {
        fprintf(stderr, "Could not create thread\n");
        return 1;
    }

    if (pthread_join(a, NULL) != 0 ||
        pthread_join(b, NULL) != 0 ||
        pthread_join(c, NULL) != 0) {
        fprintf(stderr, "Could not join thread\n");
        return 1;
    }

    sem_destroy(&semA);
    sem_destroy(&semB);
    sem_destroy(&semC);
    return 0;
}
