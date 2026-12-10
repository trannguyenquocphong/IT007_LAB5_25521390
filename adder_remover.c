#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 100

int a[MAX];
int count = 0;

sem_t mutex;
sem_t empty;
sem_t full;

void *adder(void * thread1)
{
    while(1)
    {
        int p = rand() % 100;
        
        sem_wait(&empty);
        sem_wait(&mutex);
        
        a[count] = p;
        count++;
        printf("Thread1 thêm %2d | Số phần tử hiện tại: %d\n", p, count);

        sem_post(&mutex);
        sem_post(&full);

        usleep(p*10000);
    }
    return NULL;
}

void *remover(void * thread2)
{
    while(1)
    {
        if (sem_trywait(&full) != 0)
            printf("Nothing in the array a.\n");
        else
        {
            sem_wait(&mutex);

            count--;
            int p = a[count];
            
            printf("Coder đã xóa phần tử %2d | Số phần tử còn lại: %d\n", p, count);

            sem_post(&empty);
            sem_post(&mutex);

        }

        usleep(rand() % 100 * 10000);
    }
    return NULL;
}

int main()
{
    srand(time(NULL));
    pthread_t tid_1, tid_2;

    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, MAX);
    sem_init(&full, 0, 0);

    pthread_create(&tid_1, NULL, adder, NULL);
    pthread_create(&tid_2, NULL, remover, NULL);
    
    pthread_join(tid_1, NULL);
    pthread_join(tid_2, NULL);


    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}