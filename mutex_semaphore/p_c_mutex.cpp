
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
