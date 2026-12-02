#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>


int nextToken = 101;

sem_t token_sem;

    void *
    getToken(void *arg)
{
    int id = *(int *)arg;
    int myToken;
    sem_wait(&token_sem);
        printf("Customer %d is requesting a token...\n", id);
    sleep(1); // Simulate customer arrival
    myToken = nextToken;
    nextToken++;
    sleep(1); // Simulate collecting the token
    printf("Customer %d received Token %d\n", id, myToken);
    sem_post(&token_sem);
    return NULL;
}
int main()
{
    pthread_t t[4];
    int customer[] = {1, 2, 3, 4};

    sem_init(&token_sem, 0, 1);
    
    for (int i = 0; i < 4; i++)
    {
        // Create threads and pass customer IDs
        pthread_create(&t[i], NULL, getToken, &customer[i]);
    }
    for (int i = 0; i < 4; i++)
    {
        pthread_join(t[i],NULL);
    }
    printf("\nNext Available Token: %d\n", nextToken);
    sem_destroy(&token_sem); 
     
    return 0;
}
