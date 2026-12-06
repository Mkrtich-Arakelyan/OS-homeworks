#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;
char mode;

void *increment(void *arg)
{
    (void)arg;

    for (int i = 0; i < M; i++) {
        if (mode == 'B')
            pthread_mutex_lock(&mutex);
        else if (mode == 'C')
            pthread_spin_lock(&spin);

        counter++;

        if (mode == 'B')
            pthread_mutex_unlock(&mutex);
        else if (mode == 'C')
            pthread_spin_unlock(&spin);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t threads[N];

    if (argc != 2 ||
        (argv[1][0] != 'A' && argv[1][0] != 'B' && argv[1][0] != 'C') ||
        argv[1][1] != '\0') {
        fprintf(stderr, "Usage: %s A|B|C\n", argv[0]);
        return 1;
    }

    mode = argv[1][0];

    if (mode == 'B' && pthread_mutex_init(&mutex, NULL) != 0) {
        fprintf(stderr, "Could not initialize mutex\n");
        return 1;
    }

    if (mode == 'C' && pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE) != 0) {
        fprintf(stderr, "Could not initialize spinlock\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        if (pthread_create(&threads[i], NULL, increment, NULL) != 0) {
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

    printf("Mode %c\n", mode);
    printf("Expected: %lld\n", (long long)N * M);
    printf("Actual:   %lld\n", counter);

    if (mode == 'B')
        pthread_mutex_destroy(&mutex);
    else if (mode == 'C')
        pthread_spin_destroy(&spin);

    return 0;
}
