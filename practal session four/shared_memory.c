#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main()
{
    key_t key = 1234;
    int shmid;

    // Create shared memory
    shmid = shmget(key, 1024, IPC_CREAT | 0666);

    if (shmid < 0)
    {
        perror("shmget");
        exit(1);
    }

    // Attach shared memory
    char *data = (char *)shmat(shmid, NULL, 0);

    if (data == (char *)-1)
    {
        perror("shmat");
        exit(1);
    }

    // Write data
    strcpy(data, "Hello from Shared Memory!");

    printf("Written: %s\n", data);

    // Detach shared memory
    shmdt(data);

    // Remove shared memory
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}