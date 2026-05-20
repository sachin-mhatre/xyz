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


//PRODUCER CONSUMER USING MUTEX

#include <iostream>
#include <pthread.h>
#include <unistd.h>

using namespace std;

int *buffer;
int size;
int in = 0, out = 0, count = 0;

pthread_mutex_t mutex1;

void* producer(void* arg)
{
    int item = 1;

    while (true)
    {
        pthread_mutex_lock(&mutex1);

        if (count < size)
        {
            buffer[in] = item;

            cout << "Produced: " << item << endl;

            in = (in + 1) % size;
            count++;
            item++;
        }

        pthread_mutex_unlock(&mutex1);

        sleep(1);
    }

    return NULL;
}

void* consumer(void* arg)
{
    while (true)
    {
        pthread_mutex_lock(&mutex1);

        if (count > 0)
        {
            int item = buffer[out];

            cout << "Consumed: " << item << endl;

            out = (out + 1) % size;
            count--;
        }

        pthread_mutex_unlock(&mutex1);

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

    pthread_mutex_init(&mutex1, NULL);

    pthread_create(&p1, NULL, producer, NULL);
    pthread_create(&c1, NULL, consumer, NULL);

    while (true)
        sleep(1);

    //delete[] buffer;

    return 0;
}


//DINING PHILOSOPHER USING MUTEX 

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