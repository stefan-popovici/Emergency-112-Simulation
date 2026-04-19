#include "simulator.h"

incident *init_lista_incidente( ) { 
	incident *s = (incident *)malloc(sizeof(incident));
	if(!s) return NULL;

	s->id = 0;
	strcpy(s->priority, "low");
	s->description = (char *)malloc(strlen(("test incident")) + 1);
	strcpy(s->description, "test incident");
	strcpy(s->status, "solved");

	s->prev = s;
	s->next = s;
	return s;
}

void adauga_incident(incident *s, incident *nou) { 
	nou->prev = s->prev;
	nou->next = s;
	s->prev->next = nou;
	s->prev = nou;
}

intervention *init_lista_interventii() {
	intervention *s = (intervention *)malloc(sizeof(intervention));
	if(!s) return NULL;

	s->incident = NULL;
	s->unit = NULL;

	s->prev = s;
	s->next = s;
	
	return s;
}

void queue_init(queue *q) { 
	q->front = NULL;
	q->rear = NULL;
	q->size = 0;
}

void queue_push(queue *q, void *data) {
	queue_node *nou = (queue_node *)malloc(sizeof(queue_node));
	nou->data = data;
	nou->next = NULL;

	if(!q->rear) { 
		//coada goala
		q->front = nou;
		q->rear = nou;
	} else { 
		q->rear->next = nou;
		q->rear = nou;
	}
	q->size++;
}

void *queue_pop(queue *q) { 
	if(!q->front) return NULL;

	void *data = q->front->data;
	
	queue_node *tmp =q->front;
	q->front = q->front->next;
	if(!q->front) { 
		// coada a ramas goala
		q->rear = NULL;
	}

	free(tmp);
	q->size--;
	return data;
}

void stack_push(stack_node **top, void *data) { 
	stack_node *nou = (stack_node *)malloc(sizeof(stack_node));
	nou->data = data;
	nou->next = *top;
	*top = nou;
}

void *stack_pop(stack_node **top) { 
	if(!*top) return NULL;

	void *data = (*top)->data;

	stack_node *tmp = *top;
	*top = (*top)->next;

	free(tmp);
	return data;
}

void add_incident(incident *sentinel, int id, char *priority, char *description, queue *qh, queue *qm, queue *ql) {
	incident *nou = (incident *)malloc(sizeof(incident));
	nou->id = id;
	strcpy(nou->priority, priority);
	nou->description = (char *)malloc(strlen(description) + 1);
	strcpy(nou->description, description);
	strcpy(nou->status, "queued");

	adauga_incident(sentinel, nou);

	if(strcmp(priority, "high") == 0) { 
		queue_push(qh, nou);
	} else if(strcmp(priority, "medium") == 0) { 
		queue_push(qm, nou);
	} else if(strcmp(priority, "low") == 0) { 
		queue_push(ql, nou);
	}
}

void check_units_availability(queue *q, FILE *fout) { 
	fprintf(fout, "Number of available units: %d\n", q->size);
}

void dispatch(incident *s_inc, intervention *s_int, queue *qh, queue *qm, queue *ql, queue *q_units, stack_node **d_stack, FILE *fout) { 
	queue *best_nevid = NULL;
	//cea mai importanta coada dpdv al prioritatii nevida
	if(qh->size > 0) { 
		best_nevid = qh;
	} else if (qm->size > 0) { 
		best_nevid = qm;
	} else if(ql->size > 0) {
		best_nevid = ql;
	}
	
	if(!best_nevid || !q_units->size) { 
		fprintf(fout, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	incident *inc = (incident *)queue_pop(best_nevid);
	unit *u = (unit *)queue_pop(q_units);

	strcpy(inc->status, "intervened");
	u->availability = 0;

	intervention *interv_noua = (intervention *)malloc(sizeof(intervention));
	interv_noua->incident = inc;
	interv_noua->unit = u;

	interv_noua->prev = s_int->prev;
	interv_noua->next = s_int;
	s_int->prev->next = interv_noua;
	s_int->prev = interv_noua;

	stack_push(d_stack, interv_noua);
}

void queue_push_front(queue *q, void *data) { 
	queue_node *nou = (queue_node *)malloc(sizeof(queue_node));
	nou->data = data;
	nou->next = q->front;
	if(!q->front) { 
		//coada era goala
		q->rear = nou;
	}
	q->front = nou;
	q->size++;
}

void undo_last_dispatch(intervention *s_int, queue *qh, queue *qm, queue *ql, queue *q_units, stack_node **d_stack, FILE *fout) { 
	intervention *interv = NULL;
	//scot din stiva de dispatch pana gasesc una care nu este solved
	while(*d_stack) { 
		interv = (intervention *)stack_pop(d_stack);
		if(strcmp(interv->incident->status, "solved") != 0) { 
			break;
		}
		interv = NULL;
	}

	if(!interv) { 
		//toate sunt finlizate
		fprintf(fout, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	strcpy(interv->incident->status, "queued");
	if(strcmp(interv->incident->priority, "high") == 0) { 
		queue_push_front(qh, interv->incident);
	} else if(strcmp(interv->incident->priority, "medium") == 0) { 
		queue_push_front(qm, interv->incident);
	} else if(strcmp(interv->incident->priority, "low") == 0) { 
		queue_push_front(ql, interv->incident);
	}

	//echipajul redevine avaliable si il bag in coada
	interv->unit->availability = 1;
	queue_push(q_units, interv->unit);

	//scot interventia din lista
	interv->prev->next = interv->next;
	interv->next->prev = interv->prev;

	free(interv);
}

void solved_incident(incident *s_inc, intervention *s_int, int id, queue *q_units, FILE *fout) { 
	incident *inc = s_inc->next; // primul nod "adevarat"
	while(inc != s_inc) {
		if(inc->id == id) { 
			break;
		}
		inc = inc->next;
	}

	if(inc == s_inc || strcmp(inc->status, "intervened") != 0) { 
		fprintf(fout, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	intervention *interv = s_int->next;
	while(interv != s_int) { 
		if(interv->incident == inc) { 
			break;
		}
		interv = interv->next;
	}

	strcpy(inc->status, "solved");
	interv->unit->availability = 1;
	queue_push(q_units, interv->unit);
}

void show_unit(unit *units, int ct_units, int id, FILE *fout) { 
	int i;
	for(i = 0; i < ct_units; i++) { 
		if(units[i].id == id) { 
			break;
		}
	}
	
	if(i == ct_units) { 
		fprintf(fout, "INVALID OPERATION! ERROR 404\n");
		return;
	}
	
	if(units[i].availability == 1) { 
		fprintf(fout, "Unit %d is type %c and is available\n", units[i].id, units[i].type);
	} else { 
		fprintf(fout, "Unit %d is type %c and is unavailable\n", units[i].id, units[i].type);
	}
}

void show_incident(incident *s_inc, int id, FILE *fout) { 
	incident *inc = s_inc->next;
	while(inc != s_inc) { 
		if(inc->id == id) { 
			break;
		}
		inc = inc->next;
	}
	
	if(inc == s_inc) {
		fprintf(fout, "INVALID OPERATION! ERROR 404\n");
		return;
	}
	fprintf(fout, "Incident %d has %s priority, the following description: \"%s\" and is %s\n", inc->id, inc->priority, inc->description, inc->status);
}

void show_interventions(intervention *s_int, FILE *fout) { 
	if(s_int->next == s_int) { 
		fprintf(fout, "No intervention has been initiated\n");
		return;
	}

	intervention *interv = s_int->next;
	while(interv != s_int) { 
		fprintf(fout, "Incident %d was assigned to unit %d, and has the following status: \"%s\"\n", interv->incident->id, interv->unit->id, interv->incident->status);
		interv = interv->next;
	}
}

void free_all(unit *units, incident *s_inc, intervention *s_int, queue *qh, queue *qm, queue *ql, queue *q_units, stack_node **d_stack) { 
	while(qh->front) queue_pop(qh);
	while(qm->front) queue_pop(qm);
	while(ql->front) queue_pop(ql);
	while(q_units->front) queue_pop(q_units);

	while(*d_stack) stack_pop(d_stack);

	intervention *interv = s_int->next;
	while(interv != s_int) { 
		intervention *tmp = interv;
		interv = interv->next;
		free(tmp);
	}
	free(s_int);

	incident *inc = s_inc->next;
	while(inc != s_inc) { 
		incident *tmp = inc;
		inc = inc->next;
		free(tmp->description);
		free(tmp);
	}
	free(s_inc->description);
	free(s_inc);

	free(units);
}