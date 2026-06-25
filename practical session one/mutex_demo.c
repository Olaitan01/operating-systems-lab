#include <stdio.h>
#include <pthread.h>

int counter = 0;

// Create a mutex
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function executed by each thread
void* increment(void* arg)
{
    pthread_mutex_lock(&mutex);

    counter++;
    printf("Counter = %d\n", counter);

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main()
{
    pthread_t thread1, thread2;

    pthread_create(&thread1, NULL, increment, NULL);
    pthread_create(&thread2, NULL, increment, NULL);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("\nFinal Counter = %d\n", counter);

    pthread_mutex_destroy(&mutex);

    return 0;
}