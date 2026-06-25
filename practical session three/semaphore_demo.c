#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>

#define THREADS 6

sem_t *semaphore;

void* worker(void *arg)
{
    int id = *(int*)arg;

    printf("Thread %d is waiting...\n", id);

    sem_wait(semaphore);

    printf("Thread %d entered the critical section.\n", id);

    sleep(2);

    printf("Thread %d is leaving.\n", id);

    sem_post(semaphore);

    return NULL;
}

int main()
{
    pthread_t threads[THREADS];
    int ids[THREADS];

    // Remove any previous semaphore
    sem_unlink("/mySemaphore");

    // Create semaphore with value = 3
    semaphore = sem_open("/mySemaphore", O_CREAT, 0644, 3);

    if(semaphore == SEM_FAILED)
    {
        perror("sem_open");
        return 1;
    }

    for(int i = 0; i < THREADS; i++)
    {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, worker, &ids[i]);
    }

    for(int i = 0; i < THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    sem_close(semaphore);
    sem_unlink("/mySemaphore");

    return 0;
}
