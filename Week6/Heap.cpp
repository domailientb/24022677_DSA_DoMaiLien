#include <iostream>
#include <algorithm>
using namespace std;

class heap {
public:
    int arr[1000];
    int size;
};

// MAX HEAP
void insert_1(heap &h, int x) {
    int k = h.size;
    h.arr[k] = x;
    h.size++;

    while (k > 0) {
        int p = (k - 1) / 2;
        if (h.arr[k] <= h.arr[p]) break;
        swap(h.arr[k], h.arr[p]);
        k = p;
    }
}

// MIN HEAP
void insert_2(heap &h, int x) {
    int k = h.size;
    h.arr[k] = x;
    h.size++;
    
    while (k > 0) {
        int p = (k - 1) / 2;
        if (h.arr[k] >= h.arr[p]) break;
        swap(h.arr[k], h.arr[p]);
        k = p;
    }
}

// MAX HEAP - DELETE
void delete_1(heap &h, int x) {
    int k = 0;

    while (k < h.size && h.arr[k] != x) {
        k++;
    }
    if (k == h.size) return;

    h.arr[k] = h.arr[h.size - 1];
    h.size--;

    // Dua phan tu len tren
    while (k > 0) {
        int p = (k - 1) / 2;
        if (h.arr[k] <= h.arr[p]) break;
        swap(h.arr[k], h.arr[p]);
        k = p;
    }

    // Dua phan tu xuong duoi
    while (2 * k + 1 < h.size) {
        int l = 2 * k + 1;
        int r = 2 * k + 2;
        int m = l;

        if (r < h.size && h.arr[r] > h.arr[l]) {
            m = r;
        }
        if (h.arr[k] >= h.arr[m]) break;
        swap(h.arr[k], h.arr[m]);
        k = m;
    }
}

// MIN HEAP - DELETE
void delete_2(heap &h, int x) {
    int k = 0;

    while (k < h.size && h.arr[k] != x) {
        k++;
    }
    if (k == h.size) return;
    h.arr[k] = h.arr[h.size - 1];
    h.size--;

    // Dua phan tu len tren
    while (k > 0) {
        int p = (k - 1) / 2;

        if (h.arr[k] >= h.arr[p]) break;

        swap(h.arr[k], h.arr[p]);
        k = p;
    }

    // Dua phan tu xuong duoi
    while (2 * k + 1 < h.size) {
        int l = 2 * k + 1;
        int r = 2 * k + 2;
        int m = l;

        if (r < h.size && h.arr[r] < h.arr[l]) {
            m = r;
        }
        if (h.arr[k] <= h.arr[m]) break;
        swap(h.arr[k], h.arr[m]);
        k = m;
    }
}

int main() {
    heap maxH, minH;
    maxH.size = 0;
    minH.size = 0;
    int a[] = {15, 7, 20, 3, 12, 8};
    int n = sizeof(a) / sizeof(a[0]);

    for (int i = 0; i < n; i++) {
        insert_1(maxH, a[i]);
        insert_2(minH, a[i]);
    }

    cout << "Max Heap:\n";
    for (int i = 0; i < maxH.size; i++) {
        cout << maxH.arr[i] << " ";
    }
    cout << "\nMin Heap:\n";
    for (int i = 0; i < minH.size; i++) {
        cout << minH.arr[i] << " ";
    }

    int x;
    cout << "\nNhap phan tu can xoa: ";
    cin >> x;

    delete_1(maxH, x);
    delete_2(minH, x);

    cout << "\nMax Heap sau khi xoa:\n";
    for (int i = 0; i < maxH.size; i++) {
        cout << maxH.arr[i] << " ";
    }

    cout << "\nMin Heap sau khi xoa:\n";
    for (int i = 0; i < minH.size; i++) {
        cout << minH.arr[i] << " ";
    }

    return 0;
}