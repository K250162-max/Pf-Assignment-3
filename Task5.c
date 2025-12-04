#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **buffer = NULL;
int lineCount = 0;

void insertLine(int index, const char *text) {
    if (index < 0 || index > lineCount) {
        printf("Invalid position!\n");
        return;
    }

    char **temp = realloc(buffer, (lineCount + 1) * sizeof(*buffer));
    if (!temp) {
        printf("Memory allocation failed!\n");
        return;
    }
    buffer = temp;

    for (int i = lineCount; i > index; i--) {
        buffer[i] = buffer[i - 1];
    }

    buffer[index] = malloc(strlen(text) + 1);
    if (!buffer[index]) {
        printf("Memory allocation failed!\n");
        return;
    }
    strcpy(buffer[index], text);

    lineCount++;
}

void deleteLine(int index) {
    if (index < 0 || index >= lineCount) {
        printf("Invalid line number!\n");
        return;
    }

    free(buffer[index]);

    for (int i = index; i < lineCount - 1; i++) {
        buffer[i] = buffer[i + 1];
    }

    lineCount--;

    if (lineCount > 0) {
        char **temp = realloc(buffer, lineCount * sizeof(char *));
        if (temp)
            buffer = temp;
    } else {
        free(buffer);
        buffer = NULL;
    }
}

void printAll() {
    if (lineCount == 0) {
        printf("[Empty buffer]\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        printf("%d: %s\n", i, buffer[i]);
    }
}

void saveToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++) {
        fprintf(fp, "%s\n", buffer[i]);
    }

    fclose(fp);
    printf("Saved to %s\n", filename);
}

void loadFromFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("File not found!\n");
        return;
    }

    for (int i = 0; i < lineCount; i++)
        free(buffer[i]);
    free(buffer);
    buffer = NULL;
    lineCount = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = '\0';
        insertLine(lineCount, line);
    }

    fclose(fp);
    printf("Loaded from %s\n", filename);
}

void searchEmployee() {
    int choice;
    char text[1024];
    printf("\nSearch by:\n1. Line number\n2. Text content\nEnter choice: ");
    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n');
        printf("Invalid input!\n");
        return;
    }
    getchar();

    if (choice == 1) {
        int index;
        printf("Enter line number: ");
        if (scanf("%d", &index) != 1) {
            while (getchar() != '\n');
            printf("Invalid input!\n");
            return;
        }
        if (index >= 0 && index < lineCount) {
            printf("%d: %s\n", index, buffer[index]);
        } else {
            printf("Line number out of range.\n");
        }
    } else if (choice == 2) {
        printf("Enter text to search: ");
        fgets(text, sizeof(text), stdin);
        text[strcspn(text, "\n")] = '\0';

        int found = 0;
        for (int i = 0; i < lineCount; i++) {
            if (strstr(buffer[i], text)) {
                printf("%d: %s\n", i, buffer[i]);
                found = 1;
            }
        }
        if (!found)
            printf("No matching lines found.\n");
    } else {
        printf("Invalid choice!\n");
    }
}

int main() {
    int choice, pos;
    char text[1024], filename[256];

    while (1) {
        printf("\nTEXT EDITOR MENU\n");
        printf("1. Insert line\n");
        printf("2. Delete line\n");
        printf("3. Print all lines\n");
        printf("4. Save to file\n");
        printf("5. Load from file\n");
        printf("6. Search\n");
        printf("7. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input!\n");
            continue;
        }
        getchar();

        switch (choice) {
            case 1:
                printf("Enter position: ");
                if (scanf("%d", &pos) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }
                getchar();
                printf("Enter text: ");
                fgets(text, sizeof(text), stdin);
                text[strcspn(text, "\n")] = '\0';
                insertLine(pos, text);
                break;

            case 2:
                printf("Enter line number to delete: ");
                if (scanf("%d", &pos) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid input!\n");
                    break;
                }
                deleteLine(pos);
                break;

            case 3:
                printAll();
                break;

            case 4:
                printf("Enter filename: ");
                scanf(" %[^\n]", filename);
                saveToFile(filename);
                break;

            case 5:
                printf("Enter filename: ");
                scanf(" %[^\n]", filename);
                loadFromFile(filename);
                break;

            case 6:
                searchEmployee();
                break;

            case 7:
                for (int i = 0; i < lineCount; i++)
                    free(buffer[i]);
                free(buffer);
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}

