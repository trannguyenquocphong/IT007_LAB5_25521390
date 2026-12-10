#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/types.h>

sem_t *mutex;

void processA(int *x)
{
    while(1)
    {
        sem_wait(mutex);
        *x = *x + 1;
        if (*x == 20)
            *x = 0;
        printf("%d ", *x);
        sem_post(mutex);
    }
}

void processB(int *x)
{
    while(1)
    {
        sem_wait(mutex);
        *x = *x + 1;
        if (*x == 20)
            *x = 0;
        printf("%d ", *x);
        sem_post(mutex);
    }
}

int main()
{
    int SIZE_i = sizeof(int);
    int SIZE_m = sizeof(sem_t);
    int *x = mmap(NULL, SIZE_i, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    *x = 0;
    mutex = mmap(NULL, SIZE_m, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    sem_init(mutex, 1, 1);
    pid_t pid = fork();

    if (pid == 0)
        processA(x);
    else
        processB(x);
    return 0;
}