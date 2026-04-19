#include "simulator.h"


int main () { 

	FILE *fin = fopen("dispatch.in", "r");
	FILE *fout = fopen("dispatch.out", "w");

	//citire echipaje
	int ct_units;
	fscanf(fin, "%d", &ct_units);
	unit *units = (unit *)malloc(ct_units * sizeof(unit));
	for(int i = 0; i < ct_units; i++) { 
		fscanf(fin, "%d", &units[i].id);
		fscanf(fin, " %c", &units[i].type);
		units[i].availability = 1;
	}

	incident *s_inc = init_lista_incidente();
	intervention *s_int = init_lista_interventii();

	queue queue_high, queue_medium, queue_low, queue_available_units;
	queue_init(&queue_high);
	queue_init(&queue_medium);
	queue_init(&queue_low);
	queue_init(&queue_available_units);

	for(int i = 0; i < ct_units; i++) { 
		queue_push(&queue_available_units, &units[i]);
	}

	int ct_operatii;
	fscanf(fin, "%d", &ct_operatii);
	
	stack_node *dispatch_stack = NULL;

	char operatie[30];
	for(int i = 0; i < ct_operatii; i++) { 
		fscanf(fin, "%s", operatie);
		if(strcmp(operatie, "ADD_INCIDENT") == 0) { 
			int id;
			char priority[7];
			char description[200];
			// buffer suficient de mare sper

			fscanf(fin, "%d", &id);
			fscanf(fin, " %s", priority);

			//acum trebuie sa sar peste spatiul de dupa priority si dupa prima ghilimea
			fscanf(fin, " \"%[^\"]\"", description);
			/*
				sare peste spatiu, \" arunca prima ghilimea, 
				%[^\"], citeste tot ce nu e ghilimea (adica si spatii), 
				daca nu faceam asa trebuia sa citesc caracter cu caracter si mie nu mi place fgetc
				\" arunca si ultima ghilimea
				glory to USO for teaching me this
			*/

			add_incident(s_inc, id, priority, description, &queue_high, &queue_medium, &queue_low);

		} else if(strcmp(operatie, "CHECK_UNITS_AVAILABILITY") == 0) { 
			check_units_availability(&queue_available_units, fout);
		} else if(strcmp(operatie, "DISPATCH") == 0) { 
			dispatch(s_inc, s_int, &queue_high, &queue_medium, &queue_low,&queue_available_units, &dispatch_stack, fout);
		} else if(strcmp(operatie, "UNDO_LAST_DISPATCH") == 0) {
			undo_last_dispatch(s_int, &queue_high, &queue_medium, &queue_low, &queue_available_units, &dispatch_stack, fout); 
		} else if(strcmp(operatie, "SOLVED_INCIDENT") == 0) {
			int id;
			fscanf(fin, "%d", &id);
			solved_incident(s_inc, s_int, id, &queue_available_units, fout);
		} else if(strcmp(operatie, "SHOW_UNIT") == 0) { 
			int id;
			fscanf(fin, "%d", &id);
			show_unit(units, ct_units, id, fout);
		} else if(strcmp(operatie, "SHOW_INCIDENT") == 0) { 
			int id;
			fscanf(fin, "%d", &id);
			show_incident(s_inc, id, fout);
		} else if(strcmp(operatie, "SHOW_INTERVENTIONS") == 0) { 
			show_interventions(s_int, fout);
		}
	}

	free_all(units, s_inc, s_int, &queue_high, &queue_medium, &queue_low, &queue_available_units, &dispatch_stack);

	fclose(fin);
	fclose(fout);
	return 0;
}