
#ifndef CSS342_PROJECT4_SORTS_H
#define CSS342_PROJECT4_SORTS_H

#include <iostream>
#include <vector>
using namespace std;

void MergeSort(vector<int>& items, int start, int end);
void BubbleSort(vector<int>& items, int start, int end);
void InsertionSort(vector<int>& items, int start, int end);
void QuickSort(vector<int>& items, int start, int end);
void ShellSort(vector<int>& items, int start, int end);
void IterativeMergeSort(vector<int>& items, int start, int end);

void merge(vector<int>& items, int start, int mid, int end);
int partition(vector<int>& items, int start, int end);
void iterativeMerge(vector<int>& items, vector<int>& temp, int start, int mid, int end);

//---------------------------------------------------------------------------

void MergeSort(vector<int> &items, int start, int end) {
    if (start < end) {
        int mid = (start + end) / 2;
        MergeSort(items, start, mid);
        MergeSort(items,mid + 1, end);
        merge(items, start, mid, end);
    }
}

inline void merge(vector<int> &items, int start, int mid, int end) {
    int left = mid - start + 1;
    int right = end - mid;

    vector<int> left_vec(left), right_vec(right);

    for (int i = 0; i < left; i++) {
        left_vec[i] = items[start + i];
    }
    for (int j = 0; j < right; j++) {
        right_vec[j] = items[mid + 1 + j];
    }

    int i = 0; int j = 0; int k = start;

    while (i < left && j < right) {
        if (left_vec[i] <= right_vec[j]) {
            items[k] = left_vec[i];
            i++;
        }
        else {
            items[k] = right_vec[j];
            j++;
        }
        k++;
    }

    while (i < left) {
        items[k] = left_vec[i];
        i++; k++;
    }

    while (j < right) {
        items[k] = right_vec[j];
        j++; k++;
    }
}

void BubbleSort(vector<int> &items, int start, int end) {

    bool swapped;

    for (int i = start; i < end + 1; i++) {
        swapped = false;
        for (int j = start; j < end - i; j++) {
            if (items[j] > items[j + 1]) {
                swap(items[j], items[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void InsertionSort(vector<int> &items, int start, int end) {

    for (int i = start; i <= end; i++) {
        int key = items[i];
        int j = i - 1;

        while (j >= start && items[j] > key) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

void QuickSort(vector<int> &items, int start, int end) {

    if (start < end) {
        int pivot = partition(items, start, end);
        QuickSort(items, start, pivot - 1);
        QuickSort(items, pivot + 1, end);
    }
}

inline int partition(vector<int> &items, int start, int end) {

    int pivot = items[end];
    int i = start - 1;

    for (int j = start; j < end; j++) {
        if (items[j] <= pivot) {
            i++;
            swap(items[i], items[j]);
        }
    }

    swap(items[i + 1], items[end]);
    return i + 1;
}

void ShellSort(vector<int> &items, int start, int end) {

    int size = end - start + 1;

    for (int gap = size / 2; gap > 0; gap = gap == 2 ? 1 : int(gap/2.2)) {
        for (int i = gap; i < size; i++) {
            int temp = items[i];
            int j;
            for (j = i; (j >= gap) && (temp < items[j - gap]); j -= gap) {
                items[j] = items[j - gap];
            }
            items[j] = temp;
        }
    }
}

void IterativeMergeSort(vector<int> &items, int start, int end) {

    int size = end - start + 1;
    vector<int> temp(size);

    for (int layer = 1; layer < size; layer *= 2) {
        for (int left = start; left < size - 1; left += 2 * layer) {
            int mid = min(left + layer - 1, end);
            int right = min(left + 2 * layer - 1, end);
            iterativeMerge(items, temp, left, mid, right);
        }

        for (int i = start; i <= end; i++) {
            items[i] = temp[i - start];
        }
    }
}

inline void iterativeMerge(vector<int> &items, vector<int> &temp, int start, int mid, int end) {

    int left = start;
    int right = mid + 1;
    int k = start;

    while (left <= mid && right <= end) {
        if (items[left] <= items[right]) {
            temp[k] = items[left];
            left++;
        }
        else {
            temp[k] = items[right];
            right++;
        }
        k++;
    }

    while (left <= mid) {
        temp[k] = items[left];
        left++;
        k++;
    }

    while (right <= end) {
        temp[k] = items[right];
        right++;
        k++;
    }

}

#endif //CSS342_PROJECT4_SORTS_H