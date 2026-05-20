
//READER - WRITER USING SEMAPHORE
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

using namespace std;

sem_t mutex1, wrt;
int readCount = 0;

void* reader(void* arg)
{
    int id = *((int*)arg);

    while (true)
    {
        sem_wait(&mutex1);
        readCount++;

        if (readCount == 1)
            sem_wait(&wrt);

        sem_post(&mutex1);

        cout << "Reader " << id << " is reading" << endl;
        sleep(1);

        sem_wait(&mutex1);
        readCount--;

        if (readCount == 0)
            sem_post(&wrt);

        sem_post(&mutex1);

        sleep(1);
    }

    return NULL;
}

void* writer(void* arg)
{
    int id = *((int*)arg);

    while (true)
    {
        sem_wait(&wrt);

        cout << "Writer " << id << " is writing" << endl;
        sleep(2);

        sem_post(&wrt);

        sleep(1);
    }

    return NULL;
}

int main()
{
    int nr, nw;

    cout << "Enter number of readers: ";
    cin >> nr;

    cout << "Enter number of writers: ";
    cin >> nw;

    pthread_t r[nr], w[nw];

    int rid[nr], wid[nw];

    sem_init(&mutex1, 0, 1);
    sem_init(&wrt, 0, 1);

    // Create reader threads
    for (int i = 0; i < nr; i++)
    {
        rid[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &rid[i]);
    }

    // Create writer threads
    for (int i = 0; i < nw; i++)
    {
        wid[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &wid[i]);
    }

    // Keep main thread alive
    while (true)
        sleep(1);

    return 0;
}
