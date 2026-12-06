#define _DEFAULT_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define N 4
#define M 10000

long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;
int use_spin;
int long_section;

void *update_balance(void *arg)
{
    int deposit = *(int *)arg;

    for (int i = 0; i < M; i++) {
        if (use_spin)
            pthread_spin_lock(&spin);
        else
            pthread_mutex_lock(&mutex);

        if (deposit)
            balance++;
        else
            balance--;

        if (long_section)
            usleep(100);

        if (use_spin)
            pthread_spin_unlock(&spin);
        else
            pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    if (argc != 3 ||
        (strcmp(argv[1], "mutex") != 0 && strcmp(argv[1], "spin") != 0) ||
        (strcmp(argv[2], "short") != 0 && strcmp(argv[2], "long") != 0)) {
        fprintf(stderr, "Usage: %s mutex|spin short|long\n", argv[0]);
        return 1;
    }

    use_spin = strcmp(argv[1], "spin") == 0;
    long_section = strcmp(argv[2], "long") == 0;

    int status;
    if (use_spin)
        status = pthread_spin_init(&spin, PTHREAD_PROCESS_PRIVATE);
    else
        status = pthread_mutex_init(&mutex, NULL);

    if (status != 0) {
        fprintf(stderr, "Could not initialize lock\n");
        return 1;
    }

    pthread_t threads[N];
    int deposit[N];

    for (int i = 0; i < N; i++) {
        deposit[i] = i < N / 2;
        if (pthread_create(&threads[i], NULL, update_balance, &deposit[i]) != 0) {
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

    printf("%s + %s\n", argv[1], argv[2]);
    printf("Final balance: %lld (expected 0)\n", balance);

    if (use_spin)
        pthread_spin_destroy(&spin);
    else
        pthread_mutex_destroy(&mutex);

    return 0;
}
