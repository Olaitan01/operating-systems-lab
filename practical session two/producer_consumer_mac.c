#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;
int count = 0;

// Mutex to protect the buffer
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variables
pthread_cond_t notFull = PTHREAD_COND_INITIALIZER;
pthread_cond_t notEmpty = PTHREAD_COND_INITIALIZER;

// Producer Thread
void* producer(void* arg)
{
    for (int item = 1; item <= 10; item++)
    {
        pthread_mutex_lock(&mutex);

        // Wait if buffer is full
        while (count == BUFFER_SIZE)
        {
            pthread_cond_wait(&notFull, &mutex);
        }

        buffer[in] = item;
        printf("Produced: %d\n", item);

        in = (in + 1) % BUFFER_SIZE;
        count++;

        // Notify consumer that buffer is not empty
        pthread_cond_signal(&notEmpty);

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

// Consumer Thread
void* consumer(void* arg)
{
    int item;

    for (int i = 1; i <= 10; i++)
    {
        pthread_mutex_lock(&mutex);

        // Wait if buffer is empty
        while (count == 0)
        {
            pthread_cond_wait(&notEmpty, &mutex);
        }

        item = buffer[out];
        printf("Consumed: %d\n", item);

        out = (out + 1) % BUFFER_SIZE;
        count--;

        // Notify producer that buffer has space
        pthread_cond_signal(&notFull);

        pthread_mutex_unlock(&mutex);

        sleep(2);
    }

    return NULL;
}

int main()
{
    pthread_t producerThread;
    pthread_t consumerThread;

    pthread_create(&producerThread, NULL, producer, NULL);
    pthread_create(&consumerThread, NULL, consumer, NULL);

    pthread_join(producerThread, NULL);
    pthread_join(consumerThread, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&notFull);
    pthread_cond_destroy(&notEmpty);

    return 0;
}