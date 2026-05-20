
//PRODUCER CONSUMER USING SEMAPHORE
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

int *buffer;
int size, in = 0, out = 0;

sem_t empty, full, mutex1;

void* producer(void* arg)
{
    int item = 1;

    while (true)
    {
        sem_wait(&empty);
        sem_wait(&mutex1);

        buffer[in] = item;
        cout << "Produced: " << item << endl;

        in = (in + 1) % size;
        item++;

        sem_post(&mutex1);
        sem_post(&full);

        sleep(1);
    }

    return NULL;
}

void* consumer(void* arg)
{
    while (true)
    {
        sem_wait(&full);
        sem_wait(&mutex1);

        int item = buffer[out];
        cout << "Consumed: " << item << endl;

        out = (out + 1) % size;

        sem_post(&mutex1);
        sem_post(&empty);

        sleep(2);
    }

    return NULL;
}

int main()
{
    pthread_t p1, c1;

    cout << "Enter buffer size: ";
    cin >> size;

    buffer = new int[size];

    sem_init(&empty, 0, size);
    sem_init(&full, 0, 0);
    sem_init(&mutex1, 0, 1);

    pthread_create(&p1, NULL, producer, NULL);
    pthread_create(&c1, NULL, consumer, NULL);

    while (true)
        sleep(1);

    // delete[] buffer;

    return 0;
}