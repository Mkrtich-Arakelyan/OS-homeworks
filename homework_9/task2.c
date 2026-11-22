#include <pthread.h>
#include <stdio.h>
#include <string.h>

struct ThreadData {
    const int *array;
    int start;
    int end;
    int number;
};

static void *sum_part(void *arg)
{
    const struct ThreadData *data = arg;
    int sum = 0;

    for (int i = data->start; i < data->end; ++i) {
        sum += data->array[i];
    }

    printf("Thread %d: partial sum = %d\n",
           data->number, sum);

    return NULL;
}

int main(void)
{
    int array[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int length = (int)(sizeof array / sizeof array[0]);
    int middle = length / 2;

    struct ThreadData data[2] = {
        {array, 0, middle, 1},
        {array, middle, length, 2}
    };

    pthread_t threads[2];
    int created = 0;
    int result = 0;

    for (int i = 0; i < 2; ++i) {
        int error = pthread_create(&threads[i], NULL,
                                   sum_part, &data[i]);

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
