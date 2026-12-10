#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdio.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <pthread.h>

int x1 = 1, x2 = 2, x3 = 3, x4 = 4, x5 = 5, x6 = 6;

int w, v, y, z, ans;

sem_t mutex_w, mutex_v, mutex_y1, mutex_y2, mutex_z1, mutex_z2;

void *calculate_w(void * arg)
{
    w = x1 * x2;
    printf("Đã thực hiện luồng (a): w = %d\n", w);
    sem_post(&mutex_w);
    return NULL;
}

void *calculate_v(void * arg)
{
    v = x3 * x4;
    printf("Đã thực hiện luồng (b): v = %d\n", v);
    sem_post(&mutex_v);
    return NULL;
}

void *calculate_y1(void * arg)
{
    sem_wait(&mutex_v);
    y = v * x5;
    printf("Đã thực hiện luồng (c): y = %d\n", y);
    sem_post(&mutex_v);
    sem_post(&mutex_y1);
    return NULL;
}

void *calculate_z1(void * arg)
{
    sem_wait(&mutex_v);
    z = v * x6;
    printf("Đã thực hiện luồng (d): z = %d\n", z);
    sem_post(&mutex_v);
    sem_post(&mutex_z1);
    return NULL;
}

void *calculate_y2(void * arg)
{
    sem_wait(&mutex_w);
    sem_wait(&mutex_y1);
    y = w * y;
    printf("Đã thực hiện luồng (e): y = %d\n", y);
    sem_post(&mutex_w);
    sem_post(&mutex_y2);
    return NULL;
}

void *calculate_z2(void * arg)
{
    sem_wait(&mutex_z1);
    sem_wait(&mutex_w);
    z = w * z;
    printf("Đã thực hiện luồng (f): z = %d\n", z);
    sem_post(&mutex_w);
    sem_post(&mutex_z2);
    return NULL;
}

void *calculate_ans(void * arg)
{
    sem_wait(&mutex_z2);
    sem_wait(&mutex_y2);
    ans = y + z;
    printf("Đã thực hiện luồng (g): ans = %d\n", ans);
    sem_post(&mutex_y2);
    sem_post(&mutex_z2);
    return NULL;
}

int main()
{
    sem_init(&mutex_w, 0, 0);
    sem_init(&mutex_v, 0, 0);
    sem_init(&mutex_y1, 0, 0);
    sem_init(&mutex_y2, 0, 0);
    sem_init(&mutex_z1, 0, 0);
    sem_init(&mutex_z2, 0, 0);

    pthread_t a, b, c, d, e, f, g;
    pthread_create(&a, NULL, calculate_w, NULL);
    pthread_create(&b, NULL, calculate_v, NULL);
    pthread_create(&c, NULL, calculate_y1, NULL);
    pthread_create(&d, NULL, calculate_z1, NULL);
    pthread_create(&e, NULL, calculate_y2, NULL);
    pthread_create(&f, NULL, calculate_z2, NULL);
    pthread_create(&g, NULL, calculate_ans, NULL);

    pthread_join(a, NULL);
    pthread_join(b, NULL);
    pthread_join(c, NULL);
    pthread_join(d, NULL);
    pthread_join(e, NULL);
    pthread_join(f, NULL);
    pthread_join(g, NULL);
    
    sem_destroy(&mutex_w);
    sem_destroy(&mutex_v);
    sem_destroy(&mutex_y1);
    sem_destroy(&mutex_y2);
    sem_destroy(&mutex_z1);
    sem_destroy(&mutex_z2);
    return 0;
}
