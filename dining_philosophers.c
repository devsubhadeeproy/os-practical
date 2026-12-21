#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#define N 5
pthread_mutex_t fork_mutex[N];
void *philosopher(void *num)
{
    int id = *(int *)num;
    int left = id;
    int right = (id + 1) % N;
    for (int i = 0; i < 3; i++)
    {
        printf("Philosopher %d is Thinking\n", id);
        sleep(1);
        if (id == N - 1)
        {
            pthread_mutex_lock(&fork_mutex[right]);
            printf("Philosopher %d picked Right Fork %d\n", id, right);
            pthread_mutex_lock(&fork_mutex[left]);
            printf("Philosopher %d picked Left Fork %d\n", id, left);
        }
        else
        {
            pthread_mutex_lock(&fork_mutex[left]);
            printf("Philosopher %d picked Left Fork %d\n", id, left);
            pthread_mutex_lock(&fork_mutex[right]);
            printf("Philosopher %d picked Right Fork %d\n", id, right);
        }
        printf("Philosopher %d is Eating\n", id);
        sleep(2);
        pthread_mutex_unlock(&fork_mutex[left]);
        pthread_mutex_unlock(&fork_mutex[right]);
        printf("Philosopher %d put down both forks\n", id);
    }
    return NULL;
}
int main()
{
    pthread_t thread[N];
    int id[N];
    for (int i = 0; i < N; i++)
        pthread_mutex_init(&fork_mutex[i], NULL);
    for (int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&thread[i], NULL, philosopher, &id[i]);
    }
    for (int i = 0; i < N; i++)
        pthread_join(thread[i], NULL);
    for (int i = 0; i < N; i++)
        pthread_mutex_destroy(&fork_mutex[i]);
    return 0;
}
