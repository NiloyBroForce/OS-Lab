#include <iostream>
#include <algorithm>
#include <unistd.h>
#include <pthread.h>

using namespace std;

struct data
{
    int *array;
    int first;
    int last;
};

void *sort_fun(void *arg)
{
    struct data *d = (struct data *)arg;

    int f = d->first;
    int l = d->last;

    sort(d->array + f, d->array + l);

return nullptr;
}

int main()
{

    int arr[] = {7, 12, 19, 3, 18, 4, 2, 6, 15, 8};

    pthread_t thread1, thread2;
    struct data d1, d2;
    int n=(sizeof(arr) / sizeof(arr[0]));
    int mid = (sizeof(arr)/sizeof(arr[0]))/2;

    d1.first = 0;
    d1.last = mid;
    d1.array = arr;

    d2.first = mid;
    d2.last = n;
    d2.array = arr;

    cout << "Sorted Array" << endl;

    pthread_create(&thread1, NULL, sort_fun, &d1);
    pthread_create(&thread2, NULL, sort_fun, &d2);

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    inplace_merge(arr,arr+mid,arr+n);

    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << "\t";
    }
}
