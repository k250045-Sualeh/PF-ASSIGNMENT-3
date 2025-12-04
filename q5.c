#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 10
#define MAX_BUFFER 500  


void initEditor(char ***lines, int *numLines, int *capacity) {
    *capacity = INITIAL_CAPACITY;
    *numLines = 0;

    *lines = (char **)malloc((*capacity) * sizeof(char *));
    if (*lines == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
}
void insertLine(char ***lines, int *numLines, int *capacity, int index, const char *text) {
    if (index < 0 || index > *numLines) {
        printf("Invalid index.\n");
        return;
    }

    if (*numLines == *capacity) {
        *capacity *= 2;
        char **tmp = realloc(*lines, (*capacity) * sizeof(char *));
        if (tmp == NULL) {
            printf("Error: realloc failed.\n");
            exit(1);
        }
        *lines = tmp;
    }


    for (int i = *numLines; i > index; i--) {
        (*lines)[i] = (*lines)[i - 1];
    }

    (*lines)[index] = (char *)malloc(strlen(text) + 1);
    if ((*lines)[index] == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    strcpy((*lines)[index], text);
    (*numLines)++;
}

void deleteLine(char ***lines, int *numLines, int index) {
    if (index < 0 || index >= *numLines) {
        printf("Invalid index.\n");
        return;
    }

    free((*lines)[index]);

 
    for (int i = index; i < *numLines - 1; i++) {
        (*lines)[i] = (*lines)[i + 1];
    }

    (*numLines)--;
}
void printAllLines(char **lines, int numLines) {
    printf("\n----- TEXT BUFFER -----\n");
    for (int i = 0; i < numLines; i++) {
        printf("\t%d: %s\n", i, lines[i]);
    }
    printf("======================\n\n");
}

void freeAll(char **lines, int numLines) {
    for (int i = 0; i < numLines; i++) {
        free(lines[i]);
    }
    free(lines);
}

void shrinkToFit(char ***lines, int *capacity, int numLines) {
    *capacity = numLines;

    char **tmp = realloc(*lines, (*capacity) * sizeof(char *));
    if (tmp == NULL) {
        printf("ShrinkToFit failed.\n");
        exit(1);
    }

    *lines = tmp;
}

void saveToFile(char **lines, int numLines, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: could not open file.\n");
        return;
    }

    for (int i = 0; i < numLines; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);
    printf("Saved successfully.\n");
}

void loadFromFile(char ***lines, int *numLines, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("File not found!!!\n");
        return;
    }

    // Clear old data
    for (int i = 0; i < *numLines; i++) {
        free((*lines)[i]);
    }
    *numLines = 0;

    char buffer[MAX_BUFFER];

    while (fgets(buffer, MAX_BUFFER, fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        insertLine(lines, numLines, capacity, *numLines, buffer);
    }

    fclose(fp);
    printf("Loaded successfully.\n");
}

int main() {
    char **lines;
    int numLines, capacity;

    initEditor(&lines, &numLines, &capacity);

    int choice, index;
    char buffer[MAX_BUFFER];
    char filename[100];

    while (1) {
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Print All Lines\n");
        printf("4. Shrink To Fit\n");
        printf("5. Save To File\n");
        printf("6. Load From File\n");
        printf("7. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
        case 1:
            printf("Enter index: ");
            scanf("%d", &index);
            getchar();
            printf("Enter text: ");
            fgets(buffer, MAX_BUFFER, stdin);
            buffer[strcspn(buffer, "\n")] = '\0';
            insertLine(&lines, &numLines, &capacity, index, buffer);
            break;

        case 2:
            printf("Enter index: ");
            scanf("%d", &index);
            getchar();
            deleteLine(&lines, &numLines, index);
            break;

        case 3:
            printAllLines(lines, numLines);
            break;

        case 4:
            shrinkToFit(&lines, &capacity, numLines);
            printf("Shrunk successfully.\n");
            break;

        case 5:
            printf("Filename: ");
            fgets(filename, 100, stdin);
            filename[strcspn(filename, "\n")] = '\0';
            saveToFile(lines, numLines, filename);
            break;

        case 6:
            printf("Filename: ");
            fgets(filename, 100, stdin);
            filename[strcspn(filename, "\n")] = '\0';
            loadFromFile(&lines, &numLines, &capacity, filename);
            break;

        case 7:
            freeAll(lines, numLines);
            printf("Goodbye.\n");
            return 0;

        default:
            printf("Invalid choice.\n");
        }
    }
}
