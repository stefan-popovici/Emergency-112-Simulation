# Emergency 112 Dispatch Simulator

## Overview
This project is a backend architecture simulation for a real-world emergency call dispatch system, inspired by the 112 emergency service. It efficiently manages incoming incidents, triages them based on severity levels, and allocates available intervention units automatically.

The system is built entirely in C, focusing on low-level memory management and the implementation of custom, efficient data structures.

## Key Features
* **Priority-Based Dispatching:** Incidents are categorized and routed to 'High', 'Medium', or 'Low' priority queues for immediate triage.
* **Resource Management:** Tracks the real-time availability of intervention units (e.g., police, fire trucks, ambulances) using a dedicated availability queue.
* **Action History (Undo):** Supports reversing the last dispatch operation using an `UNDO_LAST_DISPATCH` command, restoring units and incidents to their previous states.
* **Memory Safe:** Thoroughly tested to ensure zero memory leaks during dynamic allocation and deallocation, strictly validated with Valgrind.

## Under the Hood (Data Structures)
* **Circular Doubly Linked Lists (with sentinels):** Used as the core storage for the main database of incidents and active interventions.
* **Priority Queues:** Implemented using pointers to list nodes for rapid triage without duplicating heavy data structures.
* **Stacks:** Used to maintain the chronological history of dispatched interventions, enabling the O(1) Undo feature.

## Technologies Used
* **Language:** C
* **Tools:** GCC, GNU Make, Valgrind, Linux
## How to Build and Run
1. Clone the repository:
   ```bash
   git clone [https://github.com/stefan-popovici/Emergency-112-Simulation.git](https://github.com/stefan-popovici/Emergency-112-Simulation.git)
2. Build the project using the provided Makefile:
	```bash
	make build
3. Prepare the input:
	The simulator requires an input file named dispatch.in to be present in the root directory. 
	You can define the initial intervention units and the operations (e.g., ADD_INCIDENT, DISPATCH) in this file.
4. Run the simulator:
	```bash
	./simulator
5. Check the output:
	The results of the simulation, including unit statuses and dispatched interventions, will be automatically written to a file named dispatch.out.