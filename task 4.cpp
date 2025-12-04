#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastAccess;
};

void addBook(struct Book shelf[], int capacity, int *currentSize, int id, int pop, int *timer) {
    for (int i = 0; i < *currentSize; i++) {
        if (shelf[i].id == id) {
            shelf[i].popularity = pop;
            shelf[i].lastAccess = (*timer)++;
            return;
        }
    }

    if (*currentSize == capacity) {
        int minIndex = 0;
        for (int i = 1; i < *currentSize; i++) {
            if (shelf[i].lastAccess < shelf[minIndex].lastAccess)
                minIndex = i;
        }
        for (int i = minIndex; i < *currentSize - 1; i++) {
            shelf[i] = shelf[i + 1];
        }
        (*currentSize)--;
    }

    shelf[*currentSize].id = id;
    shelf[*currentSize].popularity = pop;
    shelf[*currentSize].lastAccess = (*timer)++;
    (*currentSize)++;
}

int accessBook(struct Book shelf[], int currentSize, int id, int *timer) {
    for (int i = 0; i < currentSize; i++) {
        if (shelf[i].id == id) {
            shelf[i].lastAccess = (*timer)++;
            return shelf[i].popularity;
        }
    }
    return -1;
}

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);

    struct Book shelf[1000];
    int currentSize = 0;
    int timer = 1;

    char command[10];
    int x, y;

    while (Q--) {
        scanf("%s", command);

        if (strcmp(command, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            addBook(shelf, capacity, &currentSize, x, y, &timer);
        }
        else if (strcmp(command, "ACCESS") == 0) {
            scanf("%d", &x);
            int result = accessBook(shelf, currentSize, x, &timer);
            printf("%d\n", result);
        }
    }

    return 0;
}

