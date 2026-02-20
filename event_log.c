#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Event {
    int id;
    char type[20];
    double value;
    struct Event *prev;
    struct Event *next;
} event_t;

event_t *head = NULL;
event_t *tail = NULL;
event_t *current = NULL;
int event_count = 0;
int live_mode = 0;
int next_id = 1;

event_t *create_event(int id, const char *type, double val)
{
    event_t *e = malloc(sizeof(event_t));
    if (!e) return NULL;
    e->id = id;
    strncpy(e->type, type, 19);
    e->type[19] = '\0';
    e->value = val;
    e->prev = NULL;
    e->next = NULL;
    return e;
}

void remove_oldest(void)
{
    event_t *tmp;
    if (!head) return;
    tmp = head;
    head = head->next;
    if (head) head->prev = NULL;
    else tail = NULL;
    if (current == tmp) current = head;
    free(tmp);
    event_count--;
}

void add_event(const char *type, double val)
{
    event_t *e;
    if (event_count >= 20) remove_oldest();
    e = create_event(next_id++, type, val);
    if (!e) return;
    if (!head) {
        head = tail = current = e;
    } else {
        tail->next = e;
        e->prev = tail;
        tail = e;
    }
    event_count++;
    if (live_mode)
        printf("[LIVE] New event: ID %d | %s = %.2f\n", e->id, e->type, e->value);
}

void free_all(void)
{
    event_t *tmp;
    while (head) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
    head = tail = current = NULL;
    event_count = 0;
    next_id = 1;
}

void print_current(void)
{
    if (!current) {
        printf("No events.\n");
        return;
    }
    printf("Current: ID %d | %s = %.2f\n", current->id, current->type, current->value);
}

void move_next(void)
{
    if (current && current->next) {
        current = current->next;
        print_current();
    } else {
        printf("At newest event.\n");
    }
}

void move_prev(void)
{
    if (current && current->prev) {
        current = current->prev;
        print_current();
    } else {
        printf("At oldest event.\n");
    }
}

int main(void)
{
    char cmd;
    const char *types[5];
    int i;

    types[0] = "Voltage"; types[1] = "Power"; types[2] = "Frequency";
    types[3] = "Fault";   types[4] = "Consumption";

    srand(time(NULL));
    printf("=== Smart Energy Meter Gateway Event Log ===\n");
    printf("Commands: n=next, p=prev, r=live ON, h=pause, x=exit, c=clear\n\n");

    add_event("Voltage", 230.5);
    add_event("Power", 1500.0);
    add_event("Frequency", 50.0);
    printf("Initialized – cursor at oldest event.\n");

    while (1) {
        printf("\n> ");
        cmd = getchar();
        while (getchar() != '\n');

        switch (cmd) {
            case 'n': move_next(); break;
            case 'p': move_prev(); break;
            case 'r': live_mode = 1; printf("Live display STARTED\n"); break;
            case 'h': live_mode = 0; printf("Live display PAUSED\n"); break;
            case 'x':
                printf("Terminating and saving session...\n");
                free_all();
                return 0;
            case 'c':
                printf("Clearing all events...\n");
                free_all();
                printf("History cleared.\n");
                break;
            default: printf("Invalid command.\n");
        }

        if (live_mode) {
            i = rand() % 5;
            add_event(types[i], 100.0 + (rand() % 2000));
        }
    }
}
