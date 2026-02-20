#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_USERS 15
char *users[MAX_USERS];
int adj[MAX_USERS][MAX_USERS];
int user_count = 0;

int get_index(const char *id)
{
    int i;
    for (i = 0; i < user_count; i++)
        if (strcmp(users[i], id) == 0) return i;
    return -1;
}

void add_user(const char *id)
{
    if (user_count >= MAX_USERS || get_index(id) != -1) return;
    users[user_count] = strdup(id);
    user_count++;
}

void add_interaction(const char *from, const char *to)
{
    int f = get_index(from), t = get_index(to);
    if (f != -1 && t != -1) adj[f][t] = 1;
}

void print_matrix(void)
{
    int i, j;
    printf("Adjacency Matrix:\n");
    for (i = 0; i < user_count; i++) {
        for (j = 0; j < user_count; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }
}

int main(void)
{
    int i, j;
    char cmd[10], id1[10], id2[10];
    const char *data[8][2] = {
        {"U101","U102"},{"U101","U103"},{"U102","U104"},{"U103","U105"},
        {"U104","U105"},{"U104","U106"},{"U105","U107"},{"U106","U108"}
    };

    /* Initialize globals */
    for (i = 0; i < MAX_USERS; i++) {
        users[i] = NULL;
        for (j = 0; j < MAX_USERS; j++)
            adj[i][j] = 0;
    }

    /* Load the given interaction data */
    for (i = 0; i < 8; i++) {
        add_user(data[i][0]);
        add_user(data[i][1]);
        add_interaction(data[i][0], data[i][1]);
    }

    printf("=== Social Interaction Mapping Tool ===\n");

    while (1) {
        printf("\n1=Query  2=Add interaction  3=Remove interaction  4=Print matrix  5=Exit\n> ");
        scanf("%s", cmd);

        if (cmd[0] == '5') break;

        if (cmd[0] == '1') {
            printf("User ID: "); scanf("%s", id1);
            i = get_index(id1);
            if (i == -1) {
                printf("Unknown user.\n");
                continue;
            }
            printf("Outgoing: ");
            for (j = 0; j < user_count; j++)
                if (adj[i][j]) printf("%s ", users[j]);
            printf("\nIncoming: ");
            for (j = 0; j < user_count; j++)
                if (adj[j][i]) printf("%s ", users[j]);
            printf("\n");
        }
        else if (cmd[0] == '2' || cmd[0] == '3') {
            int f, t;                     /* ← C90 compliant declaration at top of block */

            printf("From: "); scanf("%s", id1);
            printf("To: ");   scanf("%s", id2);

            f = get_index(id1);
            t = get_index(id2);

            if (f == -1 || t == -1) {
                printf("Unknown user.\n");
                continue;
            }

            if (cmd[0] == '2')
                adj[f][t] = 1;
            else
                adj[f][t] = 0;

            printf("Interaction %s.\n", cmd[0]=='2' ? "added" : "removed");
        }
        else if (cmd[0] == '4') {
            print_matrix();
        }
    }
    return 0;
}
