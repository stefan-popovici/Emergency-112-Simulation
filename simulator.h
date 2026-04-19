#ifndef tema1_h
#define tema1_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct { 
	int id;
	char type;
	int availability;
} unit;

typedef struct incident{
	int id;
	char priority[7];
	char *description;
	char status[11];
	struct incident *prev;
	struct incident *next;
} incident;

typedef struct intervention { 
	incident *incident;
	unit *unit;
	struct intervention *prev;
	struct intervention *next;
} intervention;


typedef struct { 
	unit *units;
	incident *incidents;
	intervention *interventions;
} sistem; // system nu merge e cuvant rezervat 

typedef struct queue_node { 
	void *data; 
	struct queue_node *next;
} queue_node;

typedef struct { 
	queue_node *front;
	queue_node *rear;
	int size; // pentru check units availability
} queue;

typedef struct stack_node{
	void *data;
	struct stack_node *next; 
} stack_node;

incident *init_lista_incidente();
intervention *init_lista_interventii();
void adauga_incident(incident *s, incident *nou);

void queue_init(queue *q);
void queue_push(queue *q, void *data);
void *queue_pop(queue *q);

void stack_push(stack_node **top, void *data);
void *stack_pop(stack_node **top);

void add_incident(incident *sentinel, int id, char *priority, char *description, queue *qh, queue *qm, queue *ql);
void check_units_availability(queue *q, FILE *fout);
void dispatch(incident *s_inc, intervention *s_int, queue *qh, queue *qm, queue *ql, queue *q_units, stack_node **d_stack, FILE *fout);
void queue_push_front(queue *q, void *data);
void undo_last_dispatch(intervention *s_int, queue *qh, queue *qm, queue *ql, queue *q_units, stack_node **d_stack, FILE *fout);
void solved_incident(incident *s_inc, intervention *s_int, int id, queue *q_units, FILE *fout);
void show_unit(unit *units, int ct_units, int id, FILE *fout);
void show_incident(incident *s_inc, int id, FILE *fout);
void show_interventions(intervention *s_int, FILE *fout);
void free_all(unit *units, incident *s_inc, intervention *s_int, queue *qh, queue *qm, queue *ql, queue *q_units, stack_node **d_stack);

#endif