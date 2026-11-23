// Huffman Coding (C, concise)
#include <stdio.h>
#include <stdlib.h>

struct Node {
    char data;
    unsigned freq;
    struct Node *left, *right;
};

void sort(struct Node *a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i]->freq > a[j]->freq) {
                struct Node *t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
}

void printCodes(struct Node *r, int arr[], int top) {
    if (r->left) {
        arr[top] = 0;
        printCodes(r->left, arr, top + 1);
    }
    if (r->right) {
        arr[top] = 1;
        printCodes(r->right, arr, top + 1);
    }
    if (!r->left && !r->right) {
        printf("%c: ", r->data);
        for (int i = 0; i < top; i++)
            printf("%d", arr[i]);
        printf("\n");
    }
}

int main() {
    char d[] = {'a', 'b', 'c', 'd'};
    int f[] = {5, 1, 2, 3}, n = 4;
    struct Node *a[4];

    for (int i = 0; i < n; i++) {
        a[i] = malloc(sizeof(struct Node));
        a[i]->data = d[i];
        a[i]->freq = f[i];
        a[i]->left = a[i]->right = NULL;
    }

    while (n > 1) {
        sort(a, n);
        struct Node *p = malloc(sizeof(struct Node));
        p->data = '#';
        p->freq = a[0]->freq + a[1]->freq;
        p->left = a[0];
        p->right = a[1];
        a[0] = p;
        a[1] = a[n - 1];
        n--;
    }

    int code[20];
    printCodes(a[0], code, 0);
    return 0;
}
Algorithm:
1. Input: characters and their frequencies.
2. Create a leaf node for each character; put all in a min-heap (ordered by frequency).
3. While more than one node remains in the heap:
4. Extract the two nodes with the smallest frequency (left, right).
5. Create a parent node: freq = left.freq + right.freq, with these two as children.
6. Insert the parent back into the heap.
7. The last remaining node is the root of the Huffman tree.
8. Traverse from root: left edge = 0, right edge = 1; the path to a leaf is that character's
code.
