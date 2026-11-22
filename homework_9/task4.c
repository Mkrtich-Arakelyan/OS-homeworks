#include <pthread.h>
#include <stdio.h>
#include <string.h>

static void *calculate_square(void *arg)
{
    int number = *(int *)arg;
    int square = number * number;

    printf("Square of %d is %d\n", number, square);

    return NULL;
}

int main(void)
{
    int numbers[5] = {1, 2, 3, 4, 5};
    pthread_t threads[5];
    int created = 0;
    int result = 0;

    for (int i = 0; i < 5; ++i) {
        int error = pthread_create(&threads[i], NULL,
                                   calculate_square, &numbers[i]);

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
