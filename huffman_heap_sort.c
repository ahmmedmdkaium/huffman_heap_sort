#include <stdio.h>
#include <stdlib.h>

struct MinHeapNode {
    char data;
    unsigned freq;
    struct MinHeapNode *left, *right;
};

struct MinHeap {
    unsigned size, capacity;
    struct MinHeapNode **array;
};

struct MinHeapNode *newNode(char data, unsigned freq) {
    struct MinHeapNode *node = (struct MinHeapNode *)malloc(sizeof(struct MinHeapNode));
    if (!node) { perror("malloc"); exit(EXIT_FAILURE); }
    node->data = data;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

struct MinHeap *createMinHeap(unsigned capacity) {
    struct MinHeap *heap = (struct MinHeap *)malloc(sizeof(struct MinHeap));
    if (!heap) { perror("malloc"); exit(EXIT_FAILURE); }
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (struct MinHeapNode **)malloc(capacity * sizeof(struct MinHeapNode *));
    if (!heap->array) { perror("malloc"); exit(EXIT_FAILURE); }
    return heap;
}

void swapNodes(struct MinHeapNode **a, struct MinHeapNode **b) {
    struct MinHeapNode *tmp = *a; *a = *b; *b = tmp;
}

void minHeapify(struct MinHeap *heap, int idx) {
    int smallest = idx, left = 2 * idx + 1, right = 2 * idx + 2;
    if (left < (int)heap->size && heap->array[left]->freq < heap->array[smallest]->freq)
        smallest = left;
    if (right < (int)heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
        smallest = right;
    if (smallest != idx) {
        swapNodes(&heap->array[idx], &heap->array[smallest]);
        minHeapify(heap, smallest);
    }
}

struct MinHeapNode *extractMin(struct MinHeap *heap) {
    struct MinHeapNode *min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    minHeapify(heap, 0);
    return min;
}

void insertMinHeap(struct MinHeap *heap, struct MinHeapNode *node) {
    int i = (int)heap->size++;
    while (i && node->freq < heap->array[(i - 1) / 2]->freq) {
        heap->array[i] = heap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->array[i] = node;
}

/* Huffman tree construction */
struct MinHeapNode *buildHuffmanTree(char chars[], int freq[], int n) {
    struct MinHeap *heap = createMinHeap(2 * n);
    for (int i = 0; i < n; i++) heap->array[i] = newNode(chars[i], freq[i]);
    heap->size = n;
    for (int i = (int)n / 2 - 1; i >= 0; i--) minHeapify(heap, i);

    while (heap->size > 1) {
        struct MinHeapNode *left = extractMin(heap);
        struct MinHeapNode *right = extractMin(heap);
        struct MinHeapNode *parent = newNode('$', left->freq + right->freq);
        parent->left = left; parent->right = right;
        insertMinHeap(heap, parent);
    }
    return extractMin(heap);
}

void printCodes(struct MinHeapNode *root, int arr[], int top) {
    if (!root) return;
    if (root->left) {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }
    if (root->right) {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }
    if (!root->left && !root->right) {
        printf("%c: ", root->data);
        if (top == 0) printf("0");
        for (int i = 0; i < top; i++) printf("%d", arr[i]);
        printf("\n");
    }
}

void HuffmanCodes(char chars[], int freq[], int n) {
    struct MinHeapNode *root = buildHuffmanTree(chars, freq, n);
    int arr[100];
    printf("Huffman Codes:\n");
    printCodes(root, arr, 0);
}

/* Part B: 1-indexed Max-Heap and in-place Heap Sort */
void sinkDown(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i;
    int right = 2 * i + 1;

    if (left <= n && arr[left] > arr[largest]) largest = left;
    if (right <= n && arr[right] > arr[largest]) largest = right;

    if (largest != i) {
        int temp = arr[i]; arr[i] = arr[largest]; arr[largest] = temp;
        sinkDown(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    /* Build Max-Heap */
    for (int i = n / 2; i >= 1; i--) sinkDown(arr, n, i);

    /* Extract maximum repeatedly */
    for (int i = n; i >= 2; i--) {
        int temp = arr[1]; arr[1] = arr[i]; arr[i] = temp;
        sinkDown(arr, i - 1, 1);
    }
}

int main(void) {
    printf("======================================\n");
    printf("PART A: Huffman Coding (Min-Heap)\n");
    printf("======================================\n");
    char arrA[] = {'A', 'B', 'C', 'D', 'E', 'F'};
    int freq[] = {45, 13, 12, 16, 9, 5};
    int sizeA = 6;
    HuffmanCodes(arrA, freq, sizeA);

    printf("\n======================================\n");
    printf("PART B: Heap Sort (Max-Heap)\n");
    printf("======================================\n");
    int arrB[] = {-1, 4, 10, 3, 5, 1, 8};
    int sizeB = 6;
    printf("Original Array: ");
    for (int i = 1; i <= sizeB; i++) printf("%d ", arrB[i]);
    printf("\n");

    heapSort(arrB, sizeB);

    printf("Sorted Array:   ");
    for (int i = 1; i <= sizeB; i++) printf("%d ", arrB[i]);
    printf("\n");
    return 0;
}
