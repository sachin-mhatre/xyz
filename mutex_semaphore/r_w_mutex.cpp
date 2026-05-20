// READER - WRITER USING MUTEX 
#include <iostream>
#include <pthread.h>
#include <unistd.h>

using namespace std;

pthread_mutex_t mutex1, wrt;
int readCount = 0;

void* reader(void* arg)
{
    int id = *((int*)arg);

    while (true)
    {
        pthread_mutex_lock(&mutex1);
        readCount++;

        if (readCount == 1)
            pthread_mutex_lock(&wrt);

        pthread_mutex_unlock(&mutex1);

        cout << "Reader " << id << " is reading" << endl;
        sleep(1);

        pthread_mutex_lock(&mutex1);
        readCount--;

        if (readCount == 0)
            pthread_mutex_unlock(&wrt);

        pthread_mutex_unlock(&mutex1);

        sleep(1);
    }
    return NULL;
}

void* writer(void* arg)
{
    int id = *((int*)arg);

    while (true)
    {
        pthread_mutex_lock(&wrt);

        cout << "Writer " << id << " is writing" << endl;
        sleep(2);

        pthread_mutex_unlock(&wrt);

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

    pthread_mutex_init(&mutex1, NULL);
    pthread_mutex_init(&wrt, NULL);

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

