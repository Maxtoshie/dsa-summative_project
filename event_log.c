#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * struct Event - Represents a smart meter event
 * @id: Event ID
 * @type: Type of event (e.g., Power, Fault)
 * @value: Numeric reading
 * @prev: Pointer to the previous event
 * @next: Pointer to the next event
 */
typedef struct Event
{
	int id;
	char type[20];
	double value;
	struct Event *prev;
	struct Event *next;
} event_t;

/**
 * create_event - Creates a new event node
 * @id: Event ID
 * @type: Event type string
 * @val: Reading value
 * Return: Pointer to new event or NULL
 */
event_t *create_event(int id, char *type, double val)
{
	event_t *new_node = malloc(sizeof(event_t));

	if (!new_node)
		return (NULL);
	new_node->id = id;
	strncpy(new_node->type, type, 19);
	new_node->value = val;
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}

/**
 * main - Entry point for the event gateway history log
 * Return: Always 0
 */
int main(void)
{
	event_t *head = create_event(1, "Voltage", 230.5);
	event_t *second = create_event(2, "Power", 1500.0);

	if (head && second)
	{
		head->next = second;
		second->prev = head;
		printf("Log initialized with ID: %d, Type: %s\n", head->id, head->type);
	}
	return (0);
}
