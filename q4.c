#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    int popularity;
    long long lastAccess;
} Book;

typedef struct {
    Book *books;
    int size;
    int capacity;
    long long counter;
} Shelf;

int findBook(Shelf *shelf, int id) {
    for (int i = 0; i < shelf->size; i++) {
        if (shelf->books[i].id == id)
            return i;
    }
    return -1;
}

void removeLeastRecentUsed(Shelf *shelf) {
    if (shelf->size == 0)
        return;

    int LRU = 0;
    long long minAccess = shelf->books[0].lastAccess;

    for (int i = 1; i < shelf->size; i++) {
        if (shelf->books[i].lastAccess < minAccess) {
            minAccess = shelf->books[i].lastAccess;
            LRU = i;
        }
    }

    for (int i = LRU; i < shelf->size - 1; i++) {
        shelf->books[i] = shelf->books[i + 1];
    }

    shelf->size--;
}

void addBook(Shelf *shelf, int id, int popularity) {
    int idx = findBook(shelf, id);
    shelf->counter++;

    if (idx != -1) {
        shelf->books[idx].popularity = popularity;
        shelf->books[idx].lastAccess = shelf->counter;
        return;
    }

    if (shelf->size == shelf->capacity) {
        removeLeastRecentUsed(shelf);
    }

    shelf->books[shelf->size].id = id;
    shelf->books[shelf->size].popularity = popularity;
    shelf->books[shelf->size].lastAccess = shelf->counter;
    shelf->size++;
}

int accessBook(Shelf *shelf, int id) {
    int idx = findBook(shelf, id);
    if (idx == -1)
        return -1;

    shelf->counter++;
    shelf->books[idx].lastAccess = shelf->counter;
    return shelf->books[idx].popularity;
}

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);

    Shelf shelf;
    shelf.size = 0;
    shelf.capacity = capacity;
    shelf.counter = 0;

    shelf.books = malloc(sizeof(Book) * capacity);
    if (!shelf.books) {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < Q; i++) {
        char op[10];
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            int id, popularity;
            scanf("%d %d", &id, &popularity);
            addBook(&shelf, id, popularity);
        } 
        else if (strcmp(op, "ACCESS") == 0) {
            int id;
            scanf("%d", &id);
            printf("%d\n", accessBook(&shelf, id));
        }
    }

    free(shelf.books);
    return 0;
}
