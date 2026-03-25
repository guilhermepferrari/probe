/*
 * probe.c: orchestration code for probe tool.
 * - Calls CLI Parser
 * - Calls Probe function
 * - Formats final output
 * - Handle exit codes
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	/* parse <protocol> <host>:<port> ................................... */
	// ARGUMENT VALIDATION
	//  - validate number of parameter (at least 2)
	//
	//  - check for help
	//  - check for proper: protocol argv[1], host argv[2], port argv[3]
	return EXIT_SUCCESS;
}

void raise_help() {
	printf("probe - a command line utility \n");
	printf("USAGE:\n");
}
