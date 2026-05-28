#include <stdio.h>
#include <stdlib.h>

void sort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    
}

void fcfs(int arr[], int n, int head) {
    int seek = 0;

    printf("\n--- FCFS ---\n");

    for(int i = 0; i < n; i++) {
        seek += abs(arr[i] - head);
        head = arr[i];
    }

    printf("Total Seek Time = %d\n", seek);
}

void sstf(int arr[], int n, int head) {
    int seek = 0;
    int visited[100] = {0};

    printf("\n--- SSTF ---\n");

    for(int i = 0; i < n; i++) {
        int min = 9999;
        int index = -1;

        for(int j = 0; j < n; j++) {
            if(!visited[j] && abs(arr[j] - head) < min) {
                min = abs(arr[j] - head);
                index = j;
            }
        }

        visited[index] = 1;
        seek += min;
        head = arr[index];
    }

    printf("Total Seek Time = %d\n", seek);
}

void scan(int arr[], int n, int head) {
    int seek = 0;
    int size = 200;

    int temp[100];
    for(int i = 0; i < n; i++) {
        temp[i] = arr[i];
    }

    sort(temp, n);

    int index;

    for(index = 0; index < n; index++) {
        if(temp[index] > head)
            break;
    }

    printf("\n--- SCAN ---\n");

    for(int i = index - 1; i >= 0; i--) {
        seek += abs(temp[i] - head);
        head = temp[i];
    }

    seek += abs(head - 0);
    head = 0;

    for(int i = index; i < n; i++) {
        seek += abs(temp[i] - head);
        head = temp[i];
    }

    printf("Total Seek Time = %d\n", seek);
}

void cscan(int arr[], int n, int head) {
    int seek = 0;
    int size = 200;

    int temp[100];

    for(int i = 0; i < n; i++) {
        temp[i] = arr[i];
    }

    sort(temp, n);

    int index;

    for(index = 0; index < n; index++) {
        if(temp[index] > head)
            break;
    }

    printf("\n--- C-SCAN ---\n");

    for(int i = index; i < n; i++) {
        seek += abs(temp[i] - head);
        head = temp[i];
    }

    seek += abs((size - 1) - head);
    head = 0;
    seek += (size - 1);

    for(int i = 0; i < index; i++) {
        seek += abs(temp[i] - head);
        head = temp[i];
    }

    printf("Total Seek Time = %d\n", seek);
}

int main() {
    int n, head;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    int arr[100];

    printf("Enter request queue:\n");

    for(int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    fcfs(arr, n, head);
    sstf(arr, n, head);
    scan(arr, n, head);
    cscan(arr, n, head);

    return 0;
}