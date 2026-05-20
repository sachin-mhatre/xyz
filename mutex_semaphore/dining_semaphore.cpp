
//DINING PHILOSOPHER USING SEMAPHORE 

#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

sem_t *chopstick;
int n;

void* philosopher(void* arg)
{
    int id = *((int*)arg);

    while (true)
    {
        cout << "Philosopher " << id << " is thinking" << endl;
        sleep(1);

        // Pick left and right chopsticks
        sem_wait(&chopstick[id]);
        sem_wait(&chopstick[(id + 1) % n]);

        cout << "Philosopher " << id << " is eating" << endl;
        sleep(2);

        // Release chopsticks
        sem_post(&chopstick[id]);
        sem_post(&chopstick[(id + 1) % n]);

        sleep(1);
    }

    return NULL;
}

int main()
{
    cout << "Enter number of philosophers: ";
    cin >> n;

    pthread_t p[n];
    int id[n];

    chopstick = new sem_t[n];

    // Initialize semaphores
    for (int i = 0; i < n; i++)
        sem_init(&chopstick[i], 0, 1);

    // Create philosopher threads
    for (int i = 0; i < n; i++)
    {
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    // Keep main thread alive
    while (true)
        sleep(1);

   // delete[] chopstick;

    return 0;
}