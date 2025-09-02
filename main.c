#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define nameof(x) #x
int main() {
    size_t size = 2;
    char **arr = malloc(size * sizeof(char*));
    int *done = calloc(size, sizeof(int));
    if (!arr || !done) return 1;

    char again;
    int used = 0;

    while (1) {
        char *input = malloc(128);
        if (!input) break;

        printf("Adicione a lista do TODO: ");
        fgets(input, 128, stdin);
        input[strcspn(input, "\n")] = '\0';

        *(arr + used) = input;
        *(done + used) = 0;
        used++;

        printf("\nTODO:\n");
        for (int i = 0; i < used; i++)
            printf("[%c] %d: %s\n", (*(done + i) ? 'x' : ' '), i, *(arr + i));

        if (used == size) {
            size *= 2;
            arr = realloc(arr, size * sizeof(char*));
            done = realloc(done, size * sizeof(int));
        }

        printf("Deseja adicionar mais elementos? (y/n): ");
        scanf(" %c", &again);
        getchar();
        if (again != 'y') break;
    }

    printf("Alguma tarefa foi concluída? (y/n): ");
    scanf(" %c", &again);
    getchar();
    while (again == 'y') {
        int index;
        printf("Qual o indice da tarefa concluida? ");
        scanf("%d", &index);
        getchar();
        if (index >= 0 && index < used)
            *(done + index) = 1;

        printf("\nTODO atualizado:\n");
        for (int i = 0; i < used; i++)
            printf("[%c] %d: %s\n", (*(done + i) ? 'x' : ' '), i, *(arr + i));

        printf("Marcar outra tarefa? (y/n): ");
        scanf(" %c", &again);
        getchar();
    }

    printf("Deseja remover alguma tarefa? (y/n): ");
    scanf(" %c", &again);
    getchar();
    while (again == 'y') {
        int index;
        printf("Qual o undice da tarefa a remover? ");
        scanf("%d", &index);
        getchar();
        if (index >= 0 && index < used) {
            free(*(arr + index));
            for (int i = index; i < used - 1; i++) {
                *(arr + i) = *(arr + i + 1);
                *(done + i) = *(done + i + 1);
            }
            used--;
        }

        printf("\nTODO atualizado:\n");
        for (int i = 0; i < used; i++)
            printf("[%c] %d: %s\n", (*(done + i) ? 'x' : ' '), i, *(arr + i));

        printf("Remover outra tarefa? (y/n): ");
        scanf(" %c", &again);
        getchar();
    }

    printf("\nTODO final:\n");
    for (int i = 0; i < used; i++)
        printf("[%c] %d: %s\n", (*(done + i) ? 'x' : ' '), i, *(arr + i));

    for (int i = 0; i < used; i++) free(*(arr + i));
    free(arr);
    free(done);

    return 0;
}
