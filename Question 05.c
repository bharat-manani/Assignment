#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>


typedef struct {
    char **lines;       
    int count;         
    int capacity;       
} TextBuffer;


TextBuffer* createBuffer(int initialCapacity);
void insertLine(TextBuffer *buffer, int index, const char *text);
void deleteLine(TextBuffer *buffer, int index);
void printAllLines(const TextBuffer *buffer);
void freeBuffer(TextBuffer *buffer);
void shrinkToFit(TextBuffer *buffer);
int saveToFile(const TextBuffer *buffer, const char *filename);
int loadFromFile(TextBuffer *buffer, const char *filename);
void expandBuffer(TextBuffer *buffer);
void displayBufferInfo(const TextBuffer *buffer);

#define CHECK_ALLOC(ptr) \
    if ((ptr) == NULL) { \
        fprintf(stderr, "Memory allocation failed at %s:%d\n", __FILE__, __LINE__); \
        exit(EXIT_FAILURE); \
    }

char* getLineSafely(FILE *stream) {
    size_t size = 128;  
    size_t len = 0;
    char *buffer = malloc(size);
    CHECK_ALLOC(buffer);
    
    int c;
    while ((c = fgetc(stream)) != EOF && c != '\n') {
        if (len + 1 >= size) {
            size *= 2;
            buffer = realloc(buffer, size);
            CHECK_ALLOC(buffer);
        }
        buffer[len++] = c;
    }
    
    if (len == 0 && c == EOF) {
        free(buffer);
        return NULL;
    }
    
    buffer[len] = '\0';
    
    buffer = realloc(buffer, len + 1);
    CHECK_ALLOC(buffer);
    
    return buffer;
}


TextBuffer* createBuffer(int initialCapacity) {
	int i;
    TextBuffer *buffer = malloc(sizeof(TextBuffer));
    CHECK_ALLOC(buffer);
    
    buffer->lines = malloc(sizeof(char*) * initialCapacity);
    CHECK_ALLOC(buffer->lines);
    
    buffer->count = 0;
    buffer->capacity = initialCapacity;
    
   
    for (i = 0; i < initialCapacity; i++) {
        buffer->lines[i] = NULL;
    }
    
    printf("Buffer created with capacity %d\n", initialCapacity);
    return buffer;
}


void expandBuffer(TextBuffer *buffer) {
		int i;
    int newCapacity = buffer->capacity * 2;
    char **newLines = realloc(buffer->lines, sizeof(char*) * newCapacity);
    CHECK_ALLOC(newLines);
    
   
    for ( i = buffer->capacity; i < newCapacity; i++) {
        newLines[i] = NULL;
    }
    
    buffer->lines = newLines;
    buffer->capacity = newCapacity;
    
    printf("Buffer expanded to capacity %d\n", newCapacity);
}


void insertLine(TextBuffer *buffer, int index, const char *text) {
   
    if (index < 0 || index > buffer->count) {
        fprintf(stderr, "Error: Invalid index %d. Valid range: 0 to %d\n", 
                index, buffer->count);
        return;
    }
    
   
    if (buffer->count == buffer->capacity) {
        expandBuffer(buffer);
    }
    
    
    char *newLine = malloc(strlen(text) + 1);
    CHECK_ALLOC(newLine);
    strcpy(newLine, text);
    
    
    if (index < buffer->count) {
       
        memmove(&buffer->lines[index + 1], &buffer->lines[index], 
                (buffer->count - index) * sizeof(char*));
    }
    
 
    buffer->lines[index] = newLine;
    buffer->count++;
    
    printf("Line inserted at index %d\n", index);
}


void deleteLine(TextBuffer *buffer, int index) {
  
    if (index < 0 || index >= buffer->count) {
        fprintf(stderr, "Error: Invalid index %d. Valid range: 0 to %d\n", 
                index, buffer->count - 1);
        return;
    }
    
 
    free(buffer->lines[index]);
    buffer->lines[index] = NULL;
    
   
    if (index < buffer->count - 1) {
  
        memmove(&buffer->lines[index], &buffer->lines[index + 1], 
                (buffer->count - index - 1) * sizeof(char*));
    }
    
    buffer->count--;
    buffer->lines[buffer->count] = NULL; 
    
    printf("Line deleted at index %d\n", index);
}

void printAllLines(const TextBuffer *buffer) {
		int i;
    printf("\n=== TEXT BUFFER CONTENTS (%d lines) ===\n", buffer->count);
    if (buffer->count == 0) {
        printf("Buffer is empty.\n");
        return;
    }
    
    for (i = 0; i < buffer->count; i++) {
        printf("%3d: %s\n", i, buffer->lines[i]);
    }
    printf("=== END ===\n\n");
}


void freeBuffer(TextBuffer *buffer) {
		int i;
    if (buffer == NULL) return;
    
  
    for ( i = 0; i < buffer->count; i++) {
        if (buffer->lines[i] != NULL) {
            free(buffer->lines[i]);
        }
    }
    
  
    free(buffer->lines);
    
    free(buffer);
    
    printf("All memory freed successfully.\n");
}


void shrinkToFit(TextBuffer *buffer) {
    if (buffer->count == buffer->capacity) {
        printf("Buffer already at optimal size.\n");
        return;
    }
    
    char **newLines = realloc(buffer->lines, sizeof(char*) * buffer->count);
    if (newLines == NULL) {
        fprintf(stderr, "Warning: Could not shrink buffer. Keeping current capacity.\n");
        return;
    }
    
    buffer->lines = newLines;
    buffer->capacity = buffer->count;
    
    printf("Buffer shrunk to capacity %d (saved %d pointers worth of memory)\n", 
           buffer->capacity, buffer->count);
}


int saveToFile(const TextBuffer *buffer, const char *filename) {
		int i;
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return 0;
    }
    
    for ( i = 0; i < buffer->count; i++) {
        fprintf(file, "%s\n", buffer->lines[i]);
    }
    
    fclose(file);
    printf("Buffer saved to '%s' (%d lines)\n", filename, buffer->count);
    return 1;
}


int loadFromFile(TextBuffer *buffer, const char *filename) {
		int i;
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file for reading");
        return 0;
    }
    
 
    for ( i = 0; i < buffer->count; i++) {
        free(buffer->lines[i]);
        buffer->lines[i] = NULL;
    }
    buffer->count = 0;
    
    char *line;
    int lineCount = 0;
    
    while ((line = getLineSafely(file)) != NULL) {
       
        if (buffer->count == buffer->capacity) {
            expandBuffer(buffer);
        }
        
        buffer->lines[buffer->count] = line;
        buffer->count++;
        lineCount++;
    }
    
    fclose(file);
    printf("Loaded %d lines from '%s'\n", lineCount, filename);
    return 1;
}


void displayBufferInfo(const TextBuffer *buffer) {
		int i;
    printf("\n=== BUFFER INFORMATION ===\n");
    printf("Lines stored: %d\n", buffer->count);
    printf("Current capacity: %d\n", buffer->capacity);
    printf("Utilization: %.1f%%\n", 
           (buffer->count * 100.0) / buffer->capacity);
    
  
    size_t lineMemory = 0;
    for ( i = 0; i < buffer->count; i++) {
        lineMemory += strlen(buffer->lines[i]) + 1;
    }
    size_t pointerMemory = buffer->capacity * sizeof(char*);
    size_t totalMemory = lineMemory + pointerMemory + sizeof(TextBuffer);
    
    printf("Memory usage:\n");
    printf("  Text data: %zu bytes\n", lineMemory);
    printf("  Pointer array: %zu bytes\n", pointerMemory);
    printf("  Buffer structure: %zu bytes\n", sizeof(TextBuffer));
    printf("  Total: %zu bytes (%.2f KB)\n", 
           totalMemory, totalMemory / 1024.0);
    printf("=== END INFO ===\n\n");
}


void interactiveMenu() {
    printf("\n=== MINIMAL LINE-BASED TEXT EDITOR ===\n");
    printf("Dynamic Memory Allocation Demonstration\n\n");
    
    TextBuffer *buffer = createBuffer(5);  // Start with small capacity
    
    int choice;
    	int i;
    char input[1024];  // Temporary buffer for input
    int index;
    
    do {
        printf("\n--- MENU ---\n");
        printf("1. Insert line\n");
        printf("2. Delete line\n");
        printf("3. Print all lines\n");
        printf("4. Shrink buffer to fit\n");
        printf("5. Save to file\n");
        printf("6. Load from file\n");
        printf("7. Display buffer info\n");
        printf("8. Test with many short lines\n");
        printf("9. Test with few long lines\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();  // Consume newline
        
        switch(choice) {
            case 1:
                printf("Enter line index: ");
                scanf("%d", &index);
                getchar();
                printf("Enter text: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';  // Remove newline
                insertLine(buffer, index, input);
                break;
                
            case 2:
                printf("Enter line index to delete: ");
                scanf("%d", &index);
                deleteLine(buffer, index);
                break;
                
            case 3:
                printAllLines(buffer);
                break;
                
            case 4:
                shrinkToFit(buffer);
                break;
                
            case 5:
                printf("Enter filename: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                saveToFile(buffer, input);
                break;
                
            case 6:
                printf("Enter filename: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                loadFromFile(buffer, input);
                break;
                
            case 7:
                displayBufferInfo(buffer);
                break;
                
            case 8:
               
                printf("Adding 20 short lines...\n");
                for ( i = 0; i < 20; i++) {
                    sprintf(input, "Short line %d", i);
                    insertLine(buffer, buffer->count, input);
                }
                displayBufferInfo(buffer);
                break;
                
            case 9:
                
                printf("Creating a very long line...\n");
                memset(input, 'A', 1000);
                input[1000] = '\0';
                strcat(input, " - This is a very long line!");
                insertLine(buffer, buffer->count, input);
                displayBufferInfo(buffer);
                break;
                
            case 0:
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);
    
    freeBuffer(buffer);
}

int main() {
    interactiveMenu();
    return 0;
}



