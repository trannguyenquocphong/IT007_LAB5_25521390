#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_DIFF 1390

int sells = 0;
int products = 0;

sem_t sem_full;
sem_t sem_empty;
pthread_mutex_t mtx;

void *processA(void *arg) {
    (void)arg;
    while (1) {
        sem_wait(&sem_full);
        pthread_mutex_lock(&mtx);

        sells++;
        printf("[Sell]    sells = %5d | products = %5d | diff = %4d\n",
               sells, products, products - sells);
        fflush(stdout);

        pthread_mutex_unlock(&mtx);
        sem_post(&sem_empty);

        usleep(15000);
    }
    return NULL;
}

void *processB(void *arg) {
    (void)arg;
    while (1) {
        sem_wait(&sem_empty);
        pthread_mutex_lock(&mtx);

        products++;
        printf("[Produce] sells = %5d | products = %5d | diff = %4d\n",
               sells, products, products - sells);
        fflush(stdout);

        pthread_mutex_unlock(&mtx);
        sem_post(&sem_full);

        usleep(8000);
    }
    return NULL;
}

int main(void) {
    pthread_t thA, thB;

    sem_init(&sem_full, 0, 0);
    sem_init(&sem_empty, 0, MAX_DIFF);
    pthread_mutex_init(&mtx, NULL);

    pthread_create(&thA, NULL, processA, NULL);
    pthread_create(&thB, NULL, processB, NULL);

    pthread_join(thA, NULL);
    pthread_join(thB, NULL);

    sem_destroy(&sem_full);
    sem_destroy(&sem_empty);
    pthread_mutex_destroy(&mtx);
    return 0;
}
