#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 10

char production[MAX][MAX];
char first_set[MAX], follow_set[MAX];
int n, m = 0, first_count = 0, follow_count = 0;

void find_first(char c);
void find_follow(char c);
void add_to_first(char c);
void add_to_follow(char c);

int main() {
    int i, j;
    char c;

    printf("Enter the number of productions: ");
    scanf("%d", &n);

    printf("Enter Productions (e.g., E=TR, use '#' for epsilon):\n");
    for(i = 0; i < n; i++) {
        scanf("%s", production[i]);
    }

    // --- FIRST SETS ---
    printf("\n--- FIRST SETS ---\n");
    for(i = 0; i < n; i++) {
        c = production[i][0];
        first_count = 0;
        find_first(c);
        printf("FIRST(%c) = { ", c);
        for(j = 0; j < first_count; j++) printf("%c ", first_set[j]);
        printf("}\n");
    }

    // --- FOLLOW SETS ---
    printf("\n--- FOLLOW SETS ---\n");
    for(i = 0; i < n; i++) {
        c = production[i][0];
        follow_count = 0;
        find_follow(c);
        printf("FOLLOW(%c) = { ", c);
        for(j = 0; j < follow_count; j++) printf("%c ", follow_set[j]);
        printf("}\n");
    }

    return 0;
}

void find_first(char c) {
    int j;
    if (!(isupper(c))) { // If terminal
        add_to_first(c);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (production[i][0] == c) {
            if (production[i][2] == '#') { // Epsilon case
                add_to_first('#');
            } else if (islower(production[i][2])) {
                add_to_first(production[i][2]);
            } else {
                find_first(production[i][2]);
            }
        }
    }
}

void find_follow(char c) {
    if (production[0][0] == c) add_to_follow('$'); // Start symbol gets $

    for (int i = 0; i < n; i++) {
        for (int j = 2; j < strlen(production[i]); j++) {
            if (production[i][j] == c) {
                if (production[i][j + 1] != '\0') {
                    // Follow is First of next symbol
                    find_first(production[i][j + 1]);
                }
                if (production[i][j + 1] == '\0' && c != production[i][0]) {
                    // Follow is Follow of LHS
                    find_follow(production[i][0]);
                }
            }
        }
    }
}

void add_to_first(char c) {
    for (int i = 0; i < first_count; i++) 
        if (first_set[i] == c) return;
    first_set[first_count++] = c;
}

void add_to_follow(char c) {
    if (c == '#') return; // Follow set never contains epsilon
    for (int i = 0; i < follow_count; i++) 
        if (follow_set[i] == c) return;
    follow_set[follow_count++] = c;
}