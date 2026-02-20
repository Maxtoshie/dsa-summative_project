#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *command;
    struct Node *left, *right;
} node_t;

node_t *insert(node_t *root, char *cmd)
{
    node_t *n;
    if (!root) {
        n = malloc(sizeof(node_t));
        n->command = strdup(cmd);
        n->left = n->right = NULL;
        return n;
    }
    if (strcmp(cmd, root->command) < 0)
        root->left = insert(root->left, cmd);
    else if (strcmp(cmd, root->command) > 0)
        root->right = insert(root->right, cmd);
    return root;
}

node_t *search(node_t *root, const char *cmd)
{
    int cmp;
    if (!root) return NULL;
    cmp = strcmp(cmd, root->command);
    if (cmp == 0) return root;
    return cmp < 0 ? search(root->left, cmd) : search(root->right, cmd);
}

int edit_distance(const char *s1, const char *s2)
{
    int m, n, i, j;
    int dp[51][51];
    m = strlen(s1); n = strlen(s2);
    if (m > 50 || n > 50) return 9999;
    for (i = 0; i <= m; i++) dp[i][0] = i;
    for (j = 0; j <= n; j++) dp[0][j] = j;
    for (i = 1; i <= m; i++)
        for (j = 1; j <= n; j++)
            dp[i][j] = (s1[i-1] == s2[j-1]) ? dp[i-1][j-1] :
                       1 + (dp[i-1][j] < dp[i][j-1] ? dp[i-1][j] : dp[i][j-1]);
    return dp[m][n];
}

void find_closest(node_t *root, const char *target, char *best, int *min_dist)
{
    int d;
    if (!root) return;
    d = edit_distance(root->command, target);
    if (d < *min_dist) {
        *min_dist = d;
        strcpy(best, root->command);
    }
    find_closest(root->left, target, best, min_dist);
    find_closest(root->right, target, best, min_dist);
}

int main(void)
{
    node_t *root = NULL;
    FILE *f;
    char line[100];
    char cmd[100];
    char best[100];
    int min_d;

    f = fopen("approved_commands.txt", "r");
    if (f) {
        while (fgets(line, sizeof(line), f)) {
            line[strcspn(line, "\n")] = 0;
            if (strlen(line) > 0) root = insert(root, line);
        }
        fclose(f);
    } else {
        root = insert(root, "START_UP");
        root = insert(root, "STOP_CONVEYOR");
        root = insert(root, "RESET_ALARM");
    }

    printf("=== Industrial Command Authorization ===\n");
    while (1) {
        printf("\nEnter command: ");
        if (!fgets(cmd, sizeof(cmd), stdin)) break;
        cmd[strcspn(cmd, "\n")] = 0;
        if (strlen(cmd) == 0) continue;

        if (search(root, cmd)) {
            printf("Command EXECUTED: %s\n", cmd);
        } else {
            strcpy(best, "");
            min_d = 999;
            find_closest(root, cmd, best, &min_d);
            if (min_d <= 3 && strlen(best) > 0)
                printf("Did you mean: %s ?\n", best);
            else {
                printf("Command REJECTED. Logged to review.log\n");
                f = fopen("review.log", "a");
                if (f) { fprintf(f, "Invalid: %s\n", cmd); fclose(f); }
            }
        }
    }
    return 0;
}
