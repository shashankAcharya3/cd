#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 10

char productions[MAX][MAX];
char first[MAX][MAX], follow[MAX][MAX];
char table[MAX][MAX][20];
char terminals[MAX], non_terminals[MAX];
int n, t_cnt = 0, nt_cnt = 0;

void add_to_set(char *set, char c) {
    if (c == '#') return;
    for (int i = 0; i < strlen(set); i++)
        if (set[i] == c) return;
    int len = strlen(set);
    set[len] = c;
    set[len + 1] = '\0';
}

void find_first(char *res, char c) {
    if (!isupper(c)) {
        add_to_set(res, c);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (productions[i][0] == c) {
            if (productions[i][2] == '#') add_to_set(res, '#');
            else find_first(res, productions[i][2]);
        }
    }
}

void find_follow(char *res, char c) {
    if (productions[0][0] == c) add_to_set(res, '$');
    for (int i = 0; i < n; i++) {
        for (int j = 2; j < strlen(productions[i]); j++) {
            if (productions[i][j] == c) {
                if (productions[i][j + 1] != '\0') {
                    char next_first[MAX] = "";
                    find_first(next_first, productions[i][j + 1]);
                    for (int k = 0; k < strlen(next_first); k++)
                        add_to_set(res, next_first[k]);
                } else if (c != productions[i][0]) {
                    find_follow(res, productions[i][0]);
                }
            }
        }
    }
}

int get_index(char *set, char c) {
    for (int i = 0; i < strlen(set); i++)
        if (set[i] == c) return i;
    return -1;
}

int main() {
    int i, j, k;
    printf("Enter number of productions: ");
    scanf("%d", &n);
    printf("Enter productions (e.g., E=TR, # for epsilon):\n");
    for (i = 0; i < n; i++) {
        scanf("%s", productions[i]);
        add_to_set(non_terminals, productions[i][0]);
    }

    // Identify Terminals
    add_to_set(terminals, '$');
    for (i = 0; i < n; i++) {
        for (j = 2; j < strlen(productions[i]); j++) {
            if (!isupper(productions[i][j]) && productions[i][j] != '#')
                add_to_set(terminals, productions[i][j]);
        }
    }

    nt_cnt = strlen(non_terminals);
    t_cnt = strlen(terminals);

    // Initialize Table with "---"
    for (i = 0; i < nt_cnt; i++)
        for (j = 0; j < t_cnt; j++)
            strcpy(table[i][j], "---");

    // Fill Table Logic
    for (i = 0; i < n; i++) {
        char first_of_prod[MAX] = "";
        find_first(first_of_prod, productions[i][2]);
        
        int nt_idx = get_index(non_terminals, productions[i][0]);

        for (j = 0; j < strlen(first_of_prod); j++) {
            int t_idx = get_index(terminals, first_of_prod[j]);
            if (t_idx != -1) strcpy(table[nt_idx][t_idx], productions[i]);
        }

        // Rule for Epsilon
        if (productions[i][2] == '#' || strchr(first_of_prod, '#')) {
            char follow_of_lhs[MAX] = "";
            find_follow(follow_of_lhs, productions[i][0]);
            for (k = 0; k < strlen(follow_of_lhs); k++) {
                int t_idx = get_index(terminals, follow_of_lhs[k]);
                strcpy(table[nt_idx][t_idx], productions[i]);
            }
        }
    }

    // Display Table
    printf("\n--- PREDICTIVE PARSING TABLE ---\n\n\t");
    for (i = 0; i < t_cnt; i++) printf("%c\t\t", terminals[i]);
    printf("\n__________________________________________________________________\n");

    for (i = 0; i < nt_cnt; i++) {
        printf("%c |\t", non_terminals[i]);
        for (j = 0; j < t_cnt; j++) {
            printf("%s\t\t", table[i][j]);
        }
        printf("\n");
    }

    return 0;
}