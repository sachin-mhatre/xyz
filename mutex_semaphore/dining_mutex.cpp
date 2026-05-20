
#include <iostream>
#include <pthread.h>
#include <unistd.h>

using namespace std;

pthread_mutex_t *chopstick;
int n;

void* philosopher(void* arg)
{
    int id = *((int*)arg);

    while (true)
    {
        cout << "Philosopher " << id << " is thinking" << endl;
        sleep(1);

        // Pick left and right chopsticks
        pthread_mutex_lock(&chopstick[id]);
        pthread_mutex_lock(&chopstick[(id + 1) % n]);

        cout << "Philosopher " << id << " is eating" << endl;
        sleep(2);

        // Release chopsticks
        pthread_mutex_unlock(&chopstick[id]);
        pthread_mutex_unlock(&chopstick[(id + 1) % n]);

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

    chopstick = new pthread_mutex_t[n];

    // Initialize chopsticks
    for (int i = 0; i < n; i++)
        pthread_mutex_init(&chopstick[i], NULL);

    // Create philosopher threads
    for (int i = 0; i < n; i++)
    {
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    // Keep main thread alive
    while (true)
        sleep(1);

    //delete[] chopstick;

    return 0;
}


