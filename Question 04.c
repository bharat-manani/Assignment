#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_OPERATIONS 1000

// Structure for a book
struct Book {
    int id;
    int popularity;
    int lastAccessed; 
};

struct LibraryShelf {
    struct Book* books;
    int capacity;
    int size;
    int timeCounter;
};

// Function prototypes
void initializeShelf(struct LibraryShelf* shelf, int capacity);
void addBook(struct LibraryShelf* shelf, int id, int popularity);
int accessBook(struct LibraryShelf* shelf, int id);
void updateLRU(struct LibraryShelf* shelf, int index);
int findLeastRecentlyUsed(struct LibraryShelf* shelf);
int findBookById(struct LibraryShelf* shelf, int id);
void freeShelf(struct LibraryShelf* shelf);

int main() {
	int i;
    int capacity, Q;
    
    printf("Enter capacity and number of operations: ");
    scanf("%d %d", &capacity, &Q);
    
    // Create and initialize shelf
    struct LibraryShelf shelf;
    initializeShelf(&shelf, capacity);
    
    printf("\n=== Library Shelf System ===\n");
    printf("Capacity: %d, Operations: %d\n\n", capacity, Q);
    
    for(i = 0; i < Q; i++) {
        char operation[10];
        int x, y;
        
        printf("Operation %d: ", i + 1);
        scanf("%s", operation);
        
        if(strcmp(operation, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            addBook(&shelf, x, y);
            printf("ADD %d %d executed\n", x, y);
        } 
        else if(strcmp(operation, "ACCESS") == 0) {
            scanf("%d", &x);
            int result = accessBook(&shelf, x);
            printf("ACCESS %d: %d\n", x, result);
        }
    }
    
    // Free allocated memory
    freeShelf(&shelf);
    
    return 0;
}

// Initialize the shelf with given capacity
void initializeShelf(struct LibraryShelf* shelf, int capacity) {
	int i;
    shelf->books = (struct Book*)malloc(capacity * sizeof(struct Book));
    if(shelf->books == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    
    shelf->capacity = capacity;
    shelf->size = 0;
    shelf->timeCounter = 0;
    
    
    for( i = 0; i < capacity; i++) {
        shelf->books[i].id = -1; 
        shelf->books[i].popularity = 0;
        shelf->books[i].lastAccessed = -1;
    }
}


void addBook(struct LibraryShelf* shelf, int id, int popularity) {
    int existingIndex = findBookById(shelf, id);
    int i;
    
    if(existingIndex != -1) {
        
        shelf->books[existingIndex].popularity = popularity;
        updateLRU(shelf, existingIndex);
        printf("  Updated existing book ID %d with popularity %d\n", id, popularity);
        return;
    }
    
   
    if(shelf->size < shelf->capacity) {
      
        for( i = 0; i < shelf->capacity; i++) {
            if(shelf->books[i].id == -1) {
              
                shelf->books[i].id = id;
                shelf->books[i].popularity = popularity;
                shelf->books[i].lastAccessed = shelf->timeCounter++;
                shelf->size++;
                printf("  Added book ID %d with popularity %d to empty slot\n", id, popularity);
                return;
            }
        }
    } else {
       
        int lruIndex = findLeastRecentlyUsed(shelf);
        printf("  Shelf full! Evicting book ID %d (LRU)\n", shelf->books[lruIndex].id);
        
        
        shelf->books[lruIndex].id = id;
        shelf->books[lruIndex].popularity = popularity;
        shelf->books[lruIndex].lastAccessed = shelf->timeCounter++;
        printf("  Added book ID %d with popularity %d\n", id, popularity);
    }
}


int accessBook(struct LibraryShelf* shelf, int id) {
    int index = findBookById(shelf, id);
    
    if(index == -1) {
        return -1; 
    }
    

    updateLRU(shelf, index);
    
    return shelf->books[index].popularity;
}

void updateLRU(struct LibraryShelf* shelf, int index) {
    shelf->books[index].lastAccessed = shelf->timeCounter++;
}


int findLeastRecentlyUsed(struct LibraryShelf* shelf) {
    int minTime = shelf->books[0].lastAccessed;
    int minIndex = 0;
    int i;
    
    for( i = 1; i < shelf->capacity; i++) {
        if(shelf->books[i].lastAccessed < minTime) {
            minTime = shelf->books[i].lastAccessed;
            minIndex = i;
        }
    }
    
    return minIndex;
}


int findBookById(struct LibraryShelf* shelf, int id) {
	int i;
    for(i = 0; i < shelf->capacity; i++) {
        if(shelf->books[i].id == id) {
            return i;
        }
    }
    return -1;
}


void freeShelf(struct LibraryShelf* shelf) {
    free(shelf->books);
}


void displayShelf(struct LibraryShelf* shelf) {
	int i;
    printf("\nCurrent Shelf Contents: \n");
    printf("Capacity: %d, Current Size: %d\n", shelf->capacity, shelf->size);
    printf("ID\tPopularity\tLast Accessed\n");
    printf("\n");
    
    for(i = 0; i < shelf->capacity; i++) {
        if(shelf->books[i].id != -1) {
            printf("%d\t%d\t\t%d\n", 
                   shelf->books[i].id, 
                   shelf->books[i].popularity, 
                   shelf->books[i].lastAccessed);
        } else {
            printf("[Empty]\t-\t\t-\n");
        }
    }
    printf("\n\n");
}
