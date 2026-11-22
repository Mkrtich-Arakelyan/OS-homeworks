#include <pthread.h>
#include <stdio.h>
#include <string.h>

static void *run_thread(void *arg)
{
    int number = *(int *)arg;

    printf("Thread %d is running (ID: %lu)\n",
           number, (unsigned long)pthread_self());

    return NULL;
}

int main(void)
{
    pthread_t threads[3];
    int numbers[3] = {1, 2, 3};
    int created = 0;
    int result = 0;

    for (int i = 0; i < 3; ++i) {
        int error = pthread_create(&threads[i], NULL,
                                   run_thread, &numbers[i]);

        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n",
                    strerror(error));
            result = 1;
            break;
        }

        ++created;
    }

    for (int i = 0; i < created; ++i) {
        int error = pthread_join(threads[i], NULL);

        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n",
                    strerror(error));
            result = 1;
        }
    }

    return result;
}
