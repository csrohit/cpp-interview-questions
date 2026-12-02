#include <errno.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#define MAX_VAL 10

typedef struct
{
    pthread_mutex_t mutex;
    pthread_cond_t  cv;
    int             counter;
} context_t;

void delay_ms(size_t ms)
{
    struct timespec ts;
    ts.tv_sec  = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000;
    while ((-1 == nanosleep(&ts, &ts)) && (EINTR == errno))
    {
    }
}

void* printOdd(void* arg)
{
    context_t* context = (context_t*)arg;

    while (true)
    {
        pthread_mutex_lock(&context->mutex);

        /* loop back if even number */
        while ((context->counter <= MAX_VAL) && ((context->counter & 1) == 0))
        {
            pthread_cond_wait(&context->cv, &context->mutex);
        }

        if (context->counter > MAX_VAL)
        {
            pthread_cond_signal(&context->cv);
            pthread_mutex_unlock(&context->mutex);
            break;
        }

        printf("%-10s: %3d\n", __func__, context->counter++);
        pthread_cond_signal(&context->cv);
        pthread_mutex_unlock(&context->mutex);
        delay_ms(200);
    }

    return NULL;
}

void* printEven(void* arg)
{
    context_t* context = (context_t*)arg;

    while (true)
    {
        pthread_mutex_lock(&context->mutex);

        /* loop back if even number */
        while ((context->counter <= MAX_VAL) && ((context->counter & 1) == 1))
        {
            pthread_cond_wait(&context->cv, &context->mutex);
        }

        if (context->counter > MAX_VAL)
        {
            pthread_cond_signal(&context->cv);
            pthread_mutex_unlock(&context->mutex);
            break;
        }

        printf("%-10s: %3d\n", __func__, context->counter++);
        pthread_cond_signal(&context->cv);
        pthread_mutex_unlock(&context->mutex);
        delay_ms(200);
    }

    return NULL;
}
int main()
{
    context_t context;
    pthread_mutex_init(&context.mutex, NULL);
    pthread_cond_init(&context.cv, NULL);
    context.counter = 1;

    pthread_t even, odd;

    pthread_create(&even, NULL, printOdd, &context);
    pthread_create(&odd, NULL, printEven, &context);

    pthread_join(even, NULL);
    pthread_join(odd, NULL);

    pthread_cond_destroy(&context.cv);
    pthread_mutex_destroy(&context.mutex);

    return 0;
}
