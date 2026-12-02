#include <iostream>
#include <vector>

#include <pthread.h>

using namespace std;

struct Data
{
    vector<int>& array;
    int first;
    int last;
};

void merge(vector<int>&arr, int first, int mid, int last)
{
    int n1 = mid - first + 1;
    int n2 = last - mid;

    int left[n1] ;
    int right[n2] ;

    for (int i = 0; i < n1; i++)
        left[i] = arr[first + i];

    for (int i = 0; i < n2; i++)
        right[i] = arr[mid + 1 + i];

    int i = 0;
    int j = 0;
    int k = first;

    while (i < n1 && j < n2)
    {
        if (left[i] <= right[j])
        {
            arr[k] = left[i];
            i++;
        }
        else
        {
            arr[k] = right[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        arr[k] = left[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = right[j];
        j++;
        k++;
    }

}

void mergeSort(vector<int>& arr, int first, int last)
{
    if (first >= last)
        return;

    int mid = (first + last) / 2;

    mergeSort(arr, first, mid);
    mergeSort(arr, mid + 1, last);

    merge(arr, first, mid, last);
}

// Function executed by pthread
void *sort_fun(void *arg)
{
    Data *d = (Data *)arg;

    mergeSort(d->array, d->first, d->last);

    return nullptr;
}

int main()
{
    vector<int>arr = {
        7, 12, 19, 3, 18,
        4, 2, 6, 15, 8};

    int n = arr.size();
    int mid = (n) / 2;

    pthread_t thread1, thread2;

    Data d1{arr, 0, mid};
    Data d2{arr, mid + 1, n - 1};

    pthread_create(&thread1, nullptr, sort_fun, &d1);
    pthread_create(&thread2, nullptr, sort_fun, &d2);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);

    // Merge the two sorted halves
    merge(arr, 0, mid, n - 1);

    cout << "Sorted Array: ";

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    cout << endl;

    return 0;
}
