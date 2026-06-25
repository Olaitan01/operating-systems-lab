#include <stdio.h>
#include <pthread.h>

int counter = 0;

// Function executed by each thread
void* increment(void* arg)
{
    for (int i = 0; i < 1000000; i++)
    {
        counter++;   // No mutex protection
    }

    return NULL;
}

int main()
{
    pthread_t thread1, thread2;

    // Create two threads
    pthread_create(&thread1, NULL, increment, NULL);
    pthread_create(&thread2, NULL, increment, NULL);

    // Wait for both threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    printf("Final Counter = %d\n", counter);

    return 0;
}